// LAB2B - dynamic scheduling of periodic tasks with a utility function k(t).
//
// Time is simulated in 1 ms ticks. No threads: "running" a job for one tick
// just decrements its remaining CPU time.
//
// Algorithm (recomputed on every tick), see pick_dynamic():
//   1. Drop jobs that can no longer finish before their t3 (utility would be 0).
//   2. Admission: go through the jobs by value density (weight / remaining CPU),
//      highest first, and admit a job if the admitted set can still ALL finish
//      inside their plateau (by t2) when run in earliest-t2-first order.
//   3. Run the admitted job with the earliest t2 (EDF).
//   4. Hold rule: a job's last tick is held back until finishing would land at
//      or after t1, so the job is not penalised for finishing too early.
//   5. If no admitted job can run, spare time goes to the non-admitted job
//      with the best (weight * utility at earliest finish) / remaining.
//
// Usage: ./scheduler.out            runs all systems
//        ./scheduler.out <1..3>     runs one system

#include <stdio.h>
#include <stdlib.h>

#define MAX_TASKS 16
#define MAX_JOBS 128

struct Task {
  int period;        // T: a new job is released every `period` ms
  int cpu_time;      // C: CPU ms a job needs in total
  double t1, t2, t3; // utility shape, measured from the job's release
  int weight;        // w: multiplies the utility
};

struct Job {
  int active;
  int task;      // index into tasks[]
  int release;   // absolute release time
  int remaining; // CPU ms still needed
};

struct Stats {
  int released, finished, dropped;
  double utility; // sum of weight * k(t) over finished jobs
};

enum Mode { MODE_DYNAMIC, MODE_WEIGHT_ONLY };

struct Task tasks[MAX_TASKS];
int task_count;
int horizon; // jobs are released while now < horizon
const char *system_name;

struct Job jobs[MAX_JOBS];

// ---------------------------------------------------------------- utility

// k(t): t is the finish time relative to the job's release.
double utility(double t, const struct Task *task) {
  if (t < 0)
    return 0;
  if (t < task->t1) // implies t1 > 0
    return t / task->t1;
  if (t <= task->t2)
    return 1;
  if (t < task->t3) // implies t3 > t2
    return (task->t3 - t) / (task->t3 - task->t2);
  return 0;
}

// ---------------------------------------------------------------- systems

int set_system(int system) {
  task_count = 3;
  switch (system) {
  case 1:
    system_name = "underloaded, early finish is penalised (C < t1)";
    horizon = 200;
    tasks[0] = (struct Task){.period = 50, .cpu_time = 5, .t1 = 20, .t2 = 30, .t3 = 40, .weight = 3};
    tasks[1] = (struct Task){.period = 100, .cpu_time = 10, .t1 = 40, .t2 = 60, .t3 = 80, .weight = 5};
    tasks[2] = (struct Task){.period = 40, .cpu_time = 8, .t1 = 0, .t2 = 20, .t3 = 20, .weight = 8};
    return 1;
  case 2:
    system_name = "overload inside one window (80 ms of work wanted by t=50)";
    horizon = 300;
    tasks[0] = (struct Task){.period = 100, .cpu_time = 30, .t1 = 30, .t2 = 40, .t3 = 50, .weight = 5};
    tasks[1] = (struct Task){.period = 100, .cpu_time = 20, .t1 = 25, .t2 = 50, .t3 = 55, .weight = 10};
    tasks[2] = (struct Task){.period = 100, .cpu_time = 30, .t1 = 0, .t2 = 50, .t3 = 50, .weight = 20};
    return 1;
  case 3:
    system_name = "mixed periods, strict task + long tail (t3 > T), U > 1";
    horizon = 700;
    tasks[0] = (struct Task){.period = 20, .cpu_time = 6, .t1 = 0, .t2 = 10, .t3 = 10, .weight = 10};
    tasks[1] = (struct Task){.period = 50, .cpu_time = 20, .t1 = 10, .t2 = 25, .t3 = 100, .weight = 6};
    tasks[2] = (struct Task){.period = 70, .cpu_time = 25, .t1 = 30, .t2 = 45, .t3 = 60, .weight = 8};
    return 1;
  }
  return 0;
}

// ---------------------------------------------------------------- helpers

// Finish time (relative to release) if the job ran without interruption from now.
static int earliest_finish(const struct Job *job, int now) {
  return now - job->release + job->remaining;
}

// Only the last tick decides the finish time, so only the last tick is held.
static int is_held(const struct Job *job, int now) {
  return job->remaining == 1 && now + 1 - job->release < tasks[job->task].t1;
}

static double deadline(const struct Job *job) {
  return job->release + tasks[job->task].t2;
}

static double density(const struct Job *job) {
  return (double)tasks[job->task].weight / job->remaining;
}

// ---------------------------------------------------------------- scheduling

// Baseline for comparison: highest weight first, nothing else.
static int pick_weight_only(void) {
  int best = -1;
  for (int i = 0; i < MAX_JOBS; i++) {
    if (!jobs[i].active)
      continue;
    if (best < 0 || tasks[jobs[i].task].weight > tasks[jobs[best].task].weight ||
        (tasks[jobs[i].task].weight == tasks[jobs[best].task].weight &&
         jobs[i].release < jobs[best].release))
      best = i;
  }
  return best;
}

// Returns the index of the job to run during tick [now, now+1), or -1 for idle.
static int pick_dynamic(int now) {
  int order[MAX_JOBS], n = 0;
  int admitted[MAX_JOBS], admitted_count = 0;
  int is_admitted[MAX_JOBS] = {0};

  // Active jobs sorted by value density, highest first (insertion sort).
  for (int i = 0; i < MAX_JOBS; i++) {
    if (!jobs[i].active)
      continue;
    int pos = n++;
    while (pos > 0 && density(&jobs[order[pos - 1]]) < density(&jobs[i])) {
      order[pos] = order[pos - 1];
      pos--;
    }
    order[pos] = i;
  }

  // Admission: `admitted` is kept sorted by deadline (absolute t2).
  for (int k = 0; k < n; k++) {
    int j = order[k];
    if (earliest_finish(&jobs[j], now) > tasks[jobs[j].task].t2)
      continue; // can no longer score 1, competes for spare time only

    int pos = admitted_count;
    while (pos > 0 && deadline(&jobs[admitted[pos - 1]]) > deadline(&jobs[j])) {
      admitted[pos] = admitted[pos - 1];
      pos--;
    }
    admitted[pos] = j;
    admitted_count++;

    // EDF feasibility: everything up to each deadline must fit before it.
    int feasible = 1, work = 0;
    for (int a = 0; a < admitted_count && feasible; a++) {
      work += jobs[admitted[a]].remaining;
      if (now + work > deadline(&jobs[admitted[a]]))
        feasible = 0;
    }
    if (feasible) {
      is_admitted[j] = 1;
    } else { // take it back out
      for (int a = pos; a < admitted_count - 1; a++)
        admitted[a] = admitted[a + 1];
      admitted_count--;
    }
  }

  // Run the admitted job with the earliest deadline that is not being held.
  for (int a = 0; a < admitted_count; a++)
    if (!is_held(&jobs[admitted[a]], now))
      return admitted[a];

  // Spare time: best partial value among the rest.
  int best = -1;
  double best_value = 0;
  for (int k = 0; k < n; k++) {
    int j = order[k];
    if (is_admitted[j] || is_held(&jobs[j], now))
      continue;
    const struct Task *task = &tasks[jobs[j].task];
    double finish = earliest_finish(&jobs[j], now);
    double k_reachable = finish < task->t1 ? 1 : utility(finish, task);
    double value = task->weight * k_reachable / jobs[j].remaining;
    if (value > best_value) {
      best_value = value;
      best = j;
    }
  }
  return best;
}

// ---------------------------------------------------------------- simulation

static int any_active(void) {
  for (int i = 0; i < MAX_JOBS; i++)
    if (jobs[i].active)
      return 1;
  return 0;
}

static void release_job(int task, int now) {
  for (int i = 0; i < MAX_JOBS; i++) {
    if (jobs[i].active)
      continue;
    jobs[i] = (struct Job){.active = 1, .task = task, .release = now, .remaining = tasks[task].cpu_time};
    return;
  }
  fprintf(stderr, "job pool is full\n");
  exit(1);
}

// Trace: consecutive ticks of the same job are printed as one segment.
static int segment_job = -2, segment_start;

static void flush_segment(int now, int verbose) {
  if (verbose && segment_job != -2 && now > segment_start) {
    if (segment_job < 0)
      printf("  [%4d-%4d)  idle\n", segment_start, now);
    else
      printf("  [%4d-%4d)  T%d (released %d)\n", segment_start, now, jobs[segment_job].task + 1,
             jobs[segment_job].release);
  }
  segment_job = -2;
}

// Runs the current system; returns the total weighted utility.
static double simulate(enum Mode mode, int verbose) {
  struct Stats stats[MAX_TASKS] = {0};

  for (int i = 0; i < MAX_JOBS; i++)
    jobs[i].active = 0;
  segment_job = -2;

  for (int now = 0; now < horizon || any_active(); now++) {
    // 1. Releases at the start of each period.
    if (now < horizon)
      for (int t = 0; t < task_count; t++)
        if (now % tasks[t].period == 0) {
          release_job(t, now);
          stats[t].released++;
        }

    // 2. Drop jobs that cannot reach a non-zero utility any more.
    for (int i = 0; i < MAX_JOBS; i++) {
      if (!jobs[i].active)
        continue;
      const struct Task *task = &tasks[jobs[i].task];
      int finish = earliest_finish(&jobs[i], now);
      if (finish > task->t2 && utility(finish, task) <= 0) {
        flush_segment(now, verbose);
        if (verbose)
          printf("  t=%4d       T%d (released %d) DROPPED, %d ms of work left\n", now, jobs[i].task + 1,
                 jobs[i].release, jobs[i].remaining);
        stats[jobs[i].task].dropped++;
        jobs[i].active = 0;
      }
    }

    // 3. Choose and run one job for this tick.
    int running = mode == MODE_DYNAMIC ? pick_dynamic(now) : pick_weight_only();
    if (running != segment_job) {
      flush_segment(now, verbose);
      segment_job = running;
      segment_start = now;
    }
    if (running < 0)
      continue;

    // 4. Finished?
    if (--jobs[running].remaining == 0) {
      const struct Task *task = &tasks[jobs[running].task];
      int t = now + 1 - jobs[running].release;
      double k = utility(t, task);
      flush_segment(now + 1, verbose);
      if (verbose)
        printf("  t=%4d       T%d (released %d) finished, t=%d, k=%.2f, utility %.2f\n", now + 1,
               jobs[running].task + 1, jobs[running].release, t, k, task->weight * k);
      stats[jobs[running].task].finished++;
      stats[jobs[running].task].utility += task->weight * k;
      jobs[running].active = 0;
    }
  }
  flush_segment(0, 0);

  double total = 0, max = 0;
  for (int t = 0; t < task_count; t++) {
    total += stats[t].utility;
    max += (double)stats[t].released * tasks[t].weight;
  }

  if (verbose) {
    printf("\n  task  released  finished  dropped  utility / max\n");
    for (int t = 0; t < task_count; t++)
      printf("  T%d    %8d  %8d  %7d  %7.2f / %d\n", t + 1, stats[t].released, stats[t].finished,
             stats[t].dropped, stats[t].utility, stats[t].released * tasks[t].weight);
    printf("  total utility: %.2f / %.0f (%.1f%%)\n", total, max, 100 * total / max);
  }
  return total;
}

static void run_system(int system) {
  if (!set_system(system)) {
    fprintf(stderr, "unknown system %d (use 1..3)\n", system);
    exit(1);
  }

  double load = 0;
  printf("=== System %d: %s ===\n", system, system_name);
  printf("  task     T    C    t1    t2    t3    w\n");
  for (int t = 0; t < task_count; t++) {
    printf("  T%d    %4d %4d %5.0f %5.0f %5.0f %4d\n", t + 1, tasks[t].period, tasks[t].cpu_time,
           tasks[t].t1, tasks[t].t2, tasks[t].t3, tasks[t].weight);
    load += (double)tasks[t].cpu_time / tasks[t].period;
  }
  printf("  CPU load U = %.2f, releases for %d ms\n\nSchedule:\n", load, horizon);

  double dynamic = simulate(MODE_DYNAMIC, 1);
  double weight_only = simulate(MODE_WEIGHT_ONLY, 0);
  printf("  baseline (highest weight first): %.2f, this algorithm: %.2f\n\n", weight_only, dynamic);
}

int main(int argc, char **argv) {
  if (argc > 1) {
    run_system(atoi(argv[1]));
  } else {
    for (int system = 1; system <= 3; system++)
      run_system(system);
  }
  return 0;
}
