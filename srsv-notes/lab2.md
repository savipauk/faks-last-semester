# SRSV LAB2 — chat export

Export of a conversation about choosing between LAB2 (A) and LAB2B (B), and understanding the LAB2B task model while starting `scheduler.c`.

---

## 1. Which is easier, LAB A or LAB B?

### Question

> which is easier, LAB A: […] or LAB B: […]

**LAB A — LAB2. Upravljanje sustavom kroz periodičke prekide**

Mnogi sustavi s jednostavnim periodičkim poslovima mogu se upravljati tako da sat periodički izaziva prekide, a u svakoj obradi (u svakoj periodi) obavi se samo jedan zadatak. Očekivano, zadatak mora završiti prije idućeg prekida. U protivnom, taj novi prekid prekida izvođenje prethodnog zadatka, što pomaže u otklanjanju problema ukoliko izvođenje pojedinog zadatka zapne. Na taj način pojedini zadatak neće kompromitirati ostatak sustava. Druga mogućnost je da se dozvoli produženje obrade, ali npr. najviše za jednu periodu.

Prekinuti zadatak se uobičajeno ne nastavlja nakon započinjanja i dovršetka obrade novog zadatka.

Osnovna skica takva upravljača je prikazana kodom:

```
obradi_zadatak {
    x = odaberi zadatak za obradu prema tablicama;
    obradi zadatak x
}
```

U ovoj vježbi treba simulirati ovakav način upravljanja (pokretanja sustava zadataka). U simulaciji, radi praćenja stanja i "normalnog" završetka obrade, definirati strukturu podataka koja će za svaki zadatak pratiti je li u obradi, je li prekinut i sl.

Ako zadatak nije gotov u jednoj periodi, dopustiti mu da završi u drugoj, ali samo ako mu je to druga perioda te u prethodnih 10 perioda nije bilo produljenja. U protivnom prekinuti izvođenje takvog zadatka i nastaviti sa sljedećim. Funkciju za obradu pozivati na periodički "prekid" (signal ili slično). Odabrani mehanizam MORA omogućiti novi poziv dok je stari u obradi. Ako se koristi signal (preporuka), ne zaboraviti dozvoliti prekidanje u funkciji za obradu signala (npr. sa pthread_sigmask ili postavljanjem zastavice SA_NODEFER pri registraciji funkcije sa sigaction - pogledati primjer timers-2.c).

Pseudokod takvog upravljača bi mogao biti kao u nastavku.

```
obradi_zadatak()
{
    ako je neki zadatak još u obradi {
        //prekidamo ovaj zadatak ili ne?
        ako je zadatak u obradi potrošio samo jednu periodu te
            nije bilo prekoračenja u prošlih 10 perioda
        {
            zabilježi da je dopuštena druga perioda zadatku
            vrati se iz ove funkcije //nastavi prethodni zadatak
        }
        inače {
            zabilježi da je obrada prekinuta
            prekini trenutnu obradu
            //"prekini" nekako ostvariti varijablama u kojima piše koji je zadatak u obradi
            //u obradi se periodički provjerava je li taj zadatak još uvijek aktualan
            //ako nije izlazi iz petlje i završava

            //započni sljedeći zadatak kodom ispod
        }
    }

    odaberi idući zadatak za obradu prema tablici
    ako je ovo je prazan period ili je taj zadatak popuna
        vrati se iz ove funkcije

    zabilježi trenutak reakcije

    dok je ovaj zadatak nije gotov i nije prekinut
        simuliraj djelić obrade ulaza "i" (npr. sleep 5 ms)

    ako je ovaj zadatak gotov (nije prekinut)
        označi da je obrada gotova
}
```

Zadatke odabirati prema tablicama, npr. slično kao u primjeru iz skripte 4.21.

```
zadA[] = {1, 2, 3}
zadB[] = {4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18}
zadC[] = {18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37}
zad[] = {zadA, zadB, zadC}
red[] = {0, 1, -1, 0, 1, -1, 0, 1, 2, -1} //za svaki prekid svakih 100 ms
t = 0
ind[] = {0, 0, 0}
MAXTIP[] = {3, 15, 20}

daj_iduci() {
    sljedeci_zadatak = 0
    tip = red[t]
    t = (t + 1) mod 10
    ako je tip != -1 tada
        sljedeci_zadatak = zad[tip][ind[tip]]
        ind[tip] = (ind[tip] + 1) mod MAXTIP[tip]
    vrati sljedeci_zadatak - 1 //-1 da bude indeks polja, kreće od nule
}
```

Simulacija ulaza treba biti ista kao i u zadatku LAB1.

Obzirom da je ovdje upravljaču statički definirano kada koji zadatak obrađuje (kroz tablice) ulazi moraju također imati ista vremenska svojstva, tj. ako neki ulaz provjerava u trenutku x, onda dretva koja simulira taj ulaz mora taj ulaz postaviti samo malo prije toga. Inače bi odstupanja bila nepotrebno veća (nepotrebno jer se ovdje upravljač optimira za taj skup ulaza). Stoga malo zakasniti s pokretanjem periodičkog prekida da simulatori ulaza ipak promijene stanje prije nego li upravljač dođe do ovog ulaza Npr. nakon stvaranja dretvi za simulaciju ulaza spavati 10 ms i tek tada pokrenuti generiranje prekida svakih 100 ms (od tada, s 10 ms kašnjenja prema simulatorima ulaza).

Na kraju simulacije ispisati statistiku (koja sada uključuje i broj zadataka koji su koristili dvije periode i broj zadataka koji se nisu obavili do kraja).

**LAB B — LAB2B. Dinamičko raspoređivanje zadataka**

*Uvod*

Raspoređivanje prema redu prispijeća ili prema prioritetu se najčešće koristi u ugradbenim sustavima, pogotovo onim s ograničenim sredstvima. Ipak, naglim razvojem i sve širom primjenom ugradbenih računala, javljaju se situacije u kojima ti raspoređivači nisu dovoljni. Zadatak ove vježbe je osmisliti i ostvariti novi raspoređivač za jednu takvu okolinu, opisanu ispod.

- Raspoređivač, tj. simulator raspoređivanja (ne treba koristiti dretve za zadatke u ovom labosu), treba u svakom trenutku razmatrati sve zadatke spremne za izvođenje te odlučiti koji odabrati. Nakon odabira, simulirati rad tog zadatka.
- "Pozvati" raspoređivač u svakom potrebnom trenutku: kad zadatak završi s poslom, kad se pojavi novi (na početku svoje periode), protokom vremena (npr. svake ms).
- Pretpostaviti da se zadatci mogu prekidati u izvođenju (privremeno radi raspođivača i izvođenja drugih zadataka).

*Zadatak*

Osmisliti algoritam za raspoređivanje zadataka s posebnim svojstvima.

Svi su zadatci periodički, zadani sa:

- T - periodom
- C - procesorskim vremenom potrebnim unutar svake periode
- w - težinom zadatka (bitnost za sustav/kvalitetu, "prioritet")
- k(t) - korisnost raspoređivača prema tome kad je posao dovršen, zadana grafom i parametrima t1, t2 i t3.

Slika 1. Korisnost obrade zadatka ovisno o trenutku završetka (the original image was not saved; redrawn here):

```
k(t)
 ^
1|        ________
 |       /        \
 |      /          \
 |     /            \
0+----/--------------\__________> t
 0        t1     t2   t3
```

Nula označava početak periode. Korisnost obrade zadatka je unutar [0,1] ovisno o tome kad je obrada završila u odnosu na početak intervala, tj. u ovisnosti o varijabli t:

```
 0 ≤ t ≤ t1 → k(t) = t / t1
t1 ≤ t ≤ t2 → k(t) = 1
t2 ≤ t ≤ t3 → k(t) = (t3 - t) / (t3 - t2)
```

Parametar t1 može biti u rasponu [0, t2].

Parametar t3 može biti u rasponu [t2, 10*t2].

Npr. kad je t1=0 i t3=t2 radi se o "strogom zadatku".

Zadaci se mogu (privremeno) prekidati u izvođenju radi izvođenja drugih.

Najprije napraviti nekoliko primjera (barem tri) sustava zadataka (barem po tri zadatka u svakom sustavu)

Sami osmisliti algoritam raspoređivanja. Algoritam ne mora biti optimalan, ali mora imati neku logiku zašto je tako napravljeno. Pritom, logika ne smije biti suviše jednostavna (npr. koristiti samo težinu/prioritete).

Pokazati rad programa nad izgrađenim primjerima (zapisati rezultate raspoređivanja).

### Answer

**LAB B is easier**, mainly because it is a plain deterministic simulation, while LAB A involves nested signal handlers on top of threads.

| | LAB A (periodic interrupts) | LAB B (dynamic scheduling) |
|---|---|---|
| Code | Signals, a timer, and the LAB1 input threads | One loop over milliseconds, no threads or signals |
| Spec | Pseudocode is given, so little to invent | You design the algorithm and at least three task systems yourself |
| Debugging | Timing-dependent and hard to reproduce | Same output every run, so you can check it by hand |
| Defending it | Explaining the nested-handler mechanics | Explaining why your heuristic makes sense |

**Why A is harder than it looks:**
- **Nested handlers:** the handler must be re-entrant (`SA_NODEFER`), so a new "interrupt" runs on top of the old task's stack frame. "Aborting" the old task means it only notices it is no longer current after the new one returns.
- **Sleeping in a handler:** `nanosleep` gets cut short by the next signal (`EINTR`), so the simulated work needs a retry loop.
- **Threads and signals:** you have to block the signal in the input simulator threads, or the timer signal lands on the wrong thread.
- **macOS:** `timer_create` does not exist on Darwin, so the course's `timers-2.c` example will not compile as-is. You would need `setitimer` or to run it on Linux.
- **Extension rule:** the "second period only if no overrun in the last 10 periods" bookkeeping is easy to get off by one.

**What B needs:**
- **A heuristic that isn't trivial:** for example, each millisecond pick the ready job with the highest `w × (utility you'd lose by delaying) / remaining C`.
- **The `t1` ramp:** finishing too early scores low, so a good scheduler sometimes holds a job back until its completion lands in `[t1, t2]`. Handling that gives you the "non-trivial logic" the assignment asks for.
- **Overlapping jobs:** `t3` can be up to `10·t2`, so it may exceed `T`. Decide whether a late job is dropped when the next period starts or allowed to overlap.

The one case for A is if you would rather follow a given recipe and reuse your LAB1 code than invent and justify an algorithm.

---

## 2. What do `period`, `cpu_time` and `work_periods` represent?

### Question

> ok read @scheduler.c
> i dont get what period vs cpu_time vs work_periods represents? from the graph, my interpretation is:
> period > cpu_time = t3 >= t2 >= t1 >= 0
> and spawn task t every t.period miliseconds (or whatever measure we want to use).

`scheduler.c` at that point:

```c
struct Task {
  double period;
  double cpu_time;
  double work_periods[3];
  int priority;
};
```

### Answer

Your spawn rule is right, but `cpu_time = t3` is not: `cpu_time` is an amount of work, while `t1`, `t2`, `t3` are points on the clock.

- **`period` (T):** a new job of the task is released every T ms, as you said.
- **`cpu_time` (C):** how many ms of CPU the job needs in total before it is done. It can be split into pieces by preemption.
- **`work_periods[3]` (t1, t2, t3):** these are not periods. They are moments measured from the job's release, and they only score *when the job finished*: `k(finish_time − release_time)`.

So the x-axis of the graph is the completion time, not the work done.

Example with T=20, C=4, t1=6, t2=10, t3=15, job released at 0:

| Runs during | Finishes at | k |
|---|---|---|
| 0–4 (straight away) | 4 | 4/6 = 0.67 (too early) |
| 4–8 | 8 | 1 |
| 0–2, then preempted, 10–12 | 12 | (15−12)/(15−10) = 0.6 |
| anything ending after 15 | >15 | 0 |

The relationships that actually hold:

- **Given by the spec:** `0 ≤ t1 ≤ t2 ≤ t3 ≤ 10·t2`.
- **For the task to be sensible:** `C ≤ T`, and `C ≤ t2`. A job can never finish before C ms have passed, so if `C > t2` it can never score 1.
- **Not required:** `t3 ≤ T`. The spec doesn't tie t3 to the period, so a late job can still be worth something after the next one is released. You decide whether to drop it or let them overlap.

Finishing early is penalised when `t1 > 0`, so the scheduler sometimes wants to hold a job back even though the CPU is free.

For `scheduler.c`, I'd rename `work_periods[3]` to `t1, t2, t3` and `priority` to `weight` (the spec's `w`, used as a multiplier on k, not a strict priority). You will also need per-job runtime state separate from these static parameters: release time and remaining CPU time.

---

## 3. What does "finishing" mean?

### Question

> what does "finishing" mean?

### Answer

A job is "finished" at the moment it has received its full C ms of CPU time, counted from when the scheduler first started giving it time and summed across all the pieces it ran in.

In the simulator that is just a counter per job:

1. When a job is released (at the start of its period), set `remaining = C`.
2. Each ms tick, the scheduler picks one ready job and that job's `remaining` drops by 1. All other jobs keep their `remaining` unchanged.
3. The tick where `remaining` hits 0 is the finish. Record `finish_time = now`.
4. Score it: `t = finish_time − release_time`, utility is `w · k(t)`.

So with C=4 and a release at time 20, if the job is given ticks 22, 23, 27 and 28, it finishes at 29 (the end of tick 28), `t = 9`, and that 9 is what you look up on the graph.

The job does no real work here: there are no threads and nothing is computed. "Running" a task only means decrementing its counter for that tick, which is why the spec says you don't need threads for this lab.

---

## 4. Why `C <= t2` instead of `C <= t1`?

### Question

> why C <= t2 instead of C <= t1?

### Answer

Because the job only needs to *land somewhere* in the plateau `[t1, t2]`, and the earliest it can possibly finish is `t = C` (if it runs uninterrupted from release).

- **`C ≤ t2`:** the earliest finish is at or before the end of the plateau, so there is some schedule that scores 1. This is the real feasibility condition.
- **`C > t2`:** even the best case finishes on the downward slope, so the job can never score 1.

Whether C is above or below `t1` doesn't affect feasibility, only how the scheduler should behave:

- **`t1 < C ≤ t2`:** running the job immediately already finishes inside the plateau. There is no early penalty to worry about.
- **`C < t1`:** running immediately finishes on the upward slope (too early), so the scheduler should delay it to score 1.

Requiring `C ≤ t1` would also rule out the spec's own "strict task" example, where `t1 = 0`: no job with positive C could satisfy it.

---

## 5. What if `t > t3`?

### Question

> what if t > t3?

### Answer

Then `k(t) = 0`: the graph stays flat at zero after `t3`, so the job contributes nothing no matter how much weight it has.

The practical consequence for your scheduler is that such a job is dead weight and should be dropped as soon as it becomes hopeless, not only once `t3` has passed. At any tick, the earliest a job can still finish is `now + remaining`, so:

```
if (now + remaining - release_time >= t3)  ->  abandon the job
```

Every tick spent on a job that will score 0 is a tick taken from a job that could still score something. Count these abandoned jobs in your output statistics, alongside the total utility.

One edge case to handle in `k(t)`: for a strict task `t3 == t2`, so the downward-slope formula divides by zero. Check `t > t2` with `t3 == t2` first and return 0. The same applies to `t1 == 0` on the upward slope, where `t / t1` divides by zero; return 1 there for `t ≤ t2`.

---

## 6. Are my 3 tasks a good range of examples?

### Question

> ok. do my 3 tasks satisfy a good range of examples? i'd write generate_tasks to fill the tasks array with randomly generated tasks (generating them in the way so they make sense); but i'd use only the 3 for now.

`scheduler.c` at that point:

```c
#include <stdio.h>

#define MAX_TASKS 64

struct Task {
  double period;
  double cpu_time;
  double t1, t2, t3;
  int priority;
};

void generate_tasks();
int score_finished_task(double finished_at, struct Task *task);

struct Task tasks[MAX_TASKS];

int main() {
  struct Task t1 = {.period = 100,
                    .cpu_time = 30,
                    .t1 = 30,
                    .t2 = 40,
                    .t3 = 50,
                    .priority = 10};

  struct Task t2 = {.period = 100,
                    .cpu_time = 20,
                    .t1 = 25,
                    .t2 = 50,
                    .t3 = 55,
                    .priority = 10};

  struct Task t3 = {.period = 100,
                    .cpu_time = 30,
                    .t1 = 0,
                    .t2 = 50,
                    .t3 = 50,
                    .priority = 10};

  return 0;
}

void generate_tasks() {}
```

### Answer

Not yet: this is one system, and the spec asks for at least three systems with at least three tasks each. As a single system it is a decent overload case, but it leaves most of the interesting behaviour untested.

**What this system does exercise**
- **Contention:** all three jobs want to finish by about 50, but they need 80 ms of CPU in total, so only two can score 1 (for example T1 in 0–30 and T2 in 30–50, with T3 dropped). The scheduler is forced to choose.
- **Mixed shapes:** T3 is strict, T1 has a narrow plateau, and T2 has an early penalty (`C=20 < t1=25`).

**What it doesn't exercise**
- **Weights:** all are 10, so `w` never influences a decision and several schedules tie at total 2. Make them differ, ideally so that the heaviest task is not the most urgent one.
- **Periods:** all are 100 and released together, so every period is an identical copy, and the CPU idles from about 55 to 100. No job ever arrives while another is mid-run, so preemption on arrival is never tested.
- **Long tails:** every `t3` is at or just past `t2`. Nothing has a slow decay or a `t3` beyond its period.
- **Waiting on purpose:** T2's early penalty is hidden by the contention. You want a case where the CPU is free and the right move is still to wait.

**Suggested three systems**
1. **Underloaded sanity check:** low utilisation, a couple of tasks with `C < t1`. A good scheduler scores every job at 1, but only if it delays. Greedy "run as soon as possible" visibly loses here.
2. **Overload in a window:** your current system with different weights, for example 5, 10 and 20. Check that the dropped job changes sensibly when you change the weights.
3. **Mixed periods and tails:** periods like 20, 50 and 70 so that releases interleave, one strict task with short T, and one task with a long tail (`t3` several times `t2`, possibly past T).

**Random generation**
It is fine as an extra, but keep the hand-made systems as the ones you present, since you can explain by hand why the result is right. For the generator, use a fixed seed so runs are reproducible, and draw in this order: `T`, then `C ≤ T`, `t2` in `[C, T]`, `t1` in `[0, t2]`, `t3` in `[t2, 10·t2]`.

Two small things in the file: `score_finished_task` returns `int`, but k is in `[0,1]`, so it should return `double`. Also, `t1`/`t2`/`t3` as variable names in `main` clash confusingly with the struct fields; `a`, `b`, `c` or an array initialiser would read better.
