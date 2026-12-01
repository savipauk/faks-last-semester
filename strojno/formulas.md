# ML exam formula shortlist

Dec 1, 2026 · @erik

Lectures 2 to 10, formulas only, in the notation of the scripts.

## 1. Basic concepts (P02)

**Empirical error (empirijska pogreška), 0-1 loss**

```latex
E(h|\mathcal{D}) = \frac{1}{N}\sum_{i=1}^{N} L\big(y^{(i)}, h(\mathbf{x}^{(i)})\big) \qquad L_{0\text{-}1} = \mathbf{1}\{h(\mathbf{x}) \neq y\}
```

## 2. Linear regression (P03, P04)

**Model and squared error (kvadratna pogreška)**

```latex
h(\mathbf{x};\mathbf{w}) = \mathbf{w}^{T}\mathbf{x} \qquad E(\mathbf{w}|\mathcal{D}) = \frac{1}{2}\sum_{i=1}^{N}\big(\mathbf{w}^{T}\mathbf{x}^{(i)} - y^{(i)}\big)^{2} = \frac{1}{2}(\mathbf{X}\mathbf{w}-\mathbf{y})^{T}(\mathbf{X}\mathbf{w}-\mathbf{y})
```

**Simple regression (jednostavna regresija), n = 1**

```latex
w_1 = \frac{\sum_i x^{(i)}y^{(i)} - N\bar{x}\bar{y}}{\sum_i (x^{(i)})^{2} - N\bar{x}^{2}} \qquad w_0 = \bar{y} - w_1\bar{x}
```

**Least squares (najmanji kvadrati), pseudoinverse**

```latex
\mathbf{X}^{T}\mathbf{X}\mathbf{w} = \mathbf{X}^{T}\mathbf{y} \quad\Rightarrow\quad \mathbf{w} = (\mathbf{X}^{T}\mathbf{X})^{-1}\mathbf{X}^{T}\mathbf{y} = \mathbf{X}^{+}\mathbf{y}
```

**Matrix derivatives**

```latex
\frac{d}{d\mathbf{x}}\mathbf{A}\mathbf{x} = \mathbf{A} \qquad \frac{d}{d\mathbf{x}}\mathbf{x}^{T}\mathbf{A}\mathbf{x} = \mathbf{x}^{T}(\mathbf{A}+\mathbf{A}^{T}) \qquad (\mathbf{A}\mathbf{B})^{T} = \mathbf{B}^{T}\mathbf{A}^{T}
```

**Log-probability of labels, Gaussian noise (Gaussov šum)**

```latex
p(y|\mathbf{x}) = \mathcal{N}\big(h(\mathbf{x};\mathbf{w}),\sigma^{2}\big) \qquad \ln p(\mathbf{y}|\mathbf{X}) = -N\ln(\sqrt{2\pi}\sigma) - \frac{1}{2\sigma^{2}}\sum_{i=1}^{N}\big(y^{(i)} - h(\mathbf{x}^{(i)};\mathbf{w})\big)^{2}
```

**Feature mapping (preslikavanje u prostor značajki)**

```latex
h(\mathbf{x};\mathbf{w}) = \mathbf{w}^{T}\boldsymbol\phi(\mathbf{x}) \qquad \mathbf{w} = (\boldsymbol\Phi^{T}\boldsymbol\Phi)^{-1}\boldsymbol\Phi^{T}\mathbf{y} = \boldsymbol\Phi^{+}\mathbf{y}
```

```latex
\boldsymbol\phi(x) = (1, x, x^{2}, \dots, x^{d}) \qquad \boldsymbol\phi(\mathbf{x}) = (1, x_1, x_2, x_1x_2, x_1^{2}, x_2^{2})
```

**Norms (w0 not included)**

```latex
\|\mathbf{w}\|_p = \Big(\sum_{j=1}^{m}|w_j|^{p}\Big)^{1/p} \qquad \|\mathbf{w}\|_2 = \sqrt{\mathbf{w}^{T}\mathbf{w}} \qquad \|\mathbf{w}\|_1 = \sum_{j=1}^{m}|w_j| \qquad \|\mathbf{w}\|_0 = \sum_{j=1}^{m}\mathbf{1}\{w_j \neq 0\}
```

**Regularized error: L2 (ridge, hrbatna), L1 (LASSO), L0**

```latex
E_R = E(\mathbf{w}|\mathcal{D}) + \frac{\lambda}{2}\|\mathbf{w}\|_2^{2} \qquad E_R = E(\mathbf{w}|\mathcal{D}) + \frac{\lambda}{2}\|\mathbf{w}\|_1 \qquad E_R = E(\mathbf{w}|\mathcal{D}) + \frac{\lambda}{2}\|\mathbf{w}\|_0
```

**Ridge solution**

```latex
\mathbf{w} = (\boldsymbol\Phi^{T}\boldsymbol\Phi + \lambda\mathbf{I})^{-1}\boldsymbol\Phi^{T}\mathbf{y} \qquad \lambda\mathbf{I} = \operatorname{diag}(0, \lambda, \dots, \lambda)
```

## 3. Linear discriminative models (P05)

**Signed distance (predznačena udaljenost): example to hyperplane, origin to hyperplane**

```latex
h(\mathbf{x}) = \mathbf{w}^{T}\mathbf{x} + w_0 \qquad d = \frac{h(\mathbf{x})}{\|\mathbf{w}\|} \qquad d_{0} = -\frac{w_0}{\|\mathbf{w}\|}
```

**OVO and OVR**

```latex
\text{OVO: } \binom{K}{2} \text{ models},\quad h(\mathbf{x}) = \operatorname{argmax}_i \sum_{j\neq i} \operatorname{sgn}\big(h_{ij}(\mathbf{x})\big),\quad h_{ij} = -h_{ji}
```

```latex
\text{OVR: } K \text{ models},\quad h(\mathbf{x}) = \operatorname{argmax}_j h_j(\mathbf{x}),\quad \text{positive : negative} = 1 : (K-1)
```

**Classification by regression (labels 0 and 1)**

```latex
\mathbf{w} = \boldsymbol\Phi^{+}\mathbf{y} \qquad h(\mathbf{x};\mathbf{w}) = \mathbf{1}\{\mathbf{w}^{T}\boldsymbol\phi(\mathbf{x}) \geq 0.5\}
```

**Perceptron (labels −1 and +1, f = step function)**

```latex
h(\mathbf{x};\mathbf{w}) = f\big(\mathbf{w}^{T}\boldsymbol\phi(\mathbf{x})\big) \qquad E(\mathbf{w}|\mathcal{D}) = \sum_{i=1}^{N}\max\big(0, -\mathbf{w}^{T}\boldsymbol\phi(\mathbf{x}^{(i)})y^{(i)}\big)
```

```latex
\text{misclassified } \mathbf{x}^{(i)}: \quad \mathbf{w} \leftarrow \mathbf{w} + \eta\,\boldsymbol\phi(\mathbf{x}^{(i)})\,y^{(i)}
```

## 4. Logistic regression (P06, P07)

**Sigmoid and model**

```latex
\sigma(\alpha) = \frac{1}{1+\exp(-\alpha)} \qquad \frac{d\sigma}{d\alpha} = \sigma(\alpha)\big(1-\sigma(\alpha)\big) \qquad h(\mathbf{x};\mathbf{w}) = \sigma\big(\mathbf{w}^{T}\boldsymbol\phi(\mathbf{x})\big) = P(y=1|\mathbf{x})
```

**Cross-entropy (unakrsna entropija), labels 0 and 1**

```latex
L(y, h(\mathbf{x})) = -y\ln h(\mathbf{x}) - (1-y)\ln\big(1-h(\mathbf{x})\big) \qquad E(\mathbf{w}|\mathcal{D}) = \frac{1}{N}\sum_{i=1}^{N} L\big(y^{(i)}, h(\mathbf{x}^{(i)})\big)
```

**Bernoulli label (start of the derivation)**

```latex
P(y|\mathbf{x}) = h(\mathbf{x})^{y}\big(1-h(\mathbf{x})\big)^{1-y} \qquad E(\mathbf{w}|\mathcal{D}) \propto -\ln P(\mathbf{y}|\mathbf{X})
```

**Gradient and updates: batch (grupni), stochastic (stohastički)**

```latex
\nabla_{\mathbf{w}} L = \big(h(\mathbf{x}) - y\big)\boldsymbol\phi(\mathbf{x}) \qquad \mathbf{w} \leftarrow \mathbf{w} - \eta\sum_{i=1}^{N}\big(h(\mathbf{x}^{(i)}) - y^{(i)}\big)\boldsymbol\phi(\mathbf{x}^{(i)}) \qquad \mathbf{w} \leftarrow \mathbf{w} - \eta\big(h(\mathbf{x}^{(i)}) - y^{(i)}\big)\boldsymbol\phi(\mathbf{x}^{(i)})
```

**L2 regularization, weight decay (propadanje težina); w0 without the factor (1 − ηλ)**

```latex
E_R = \sum_{i=1}^{N} L\big(y^{(i)}, h(\mathbf{x}^{(i)})\big) + \frac{\lambda}{2}\mathbf{w}^{T}\mathbf{w} \qquad \mathbf{w} \leftarrow \mathbf{w}(1-\eta\lambda) - \eta\sum_{i=1}^{N}\big(h(\mathbf{x}^{(i)}) - y^{(i)}\big)\boldsymbol\phi(\mathbf{x}^{(i)})
```

**Line search (linijsko pretraživanje)**

```latex
\eta^{*} = \operatorname{argmin}_{\eta}\, f(\mathbf{x} + \eta\Delta\mathbf{x}), \qquad \Delta\mathbf{x} = -\nabla f(\mathbf{x})
```

**Convexity (konveksnost)**

```latex
f\big(t\mathbf{x}_1 + (1-t)\mathbf{x}_2\big) \leq t f(\mathbf{x}_1) + (1-t) f(\mathbf{x}_2), \quad t \in [0,1]
```

**Newton's method: quadratic approximation, update**

```latex
f(\mathbf{x}) \approx f(\mathbf{x}_t) + \nabla f(\mathbf{x}_t)^{T}(\mathbf{x}-\mathbf{x}_t) + \frac{1}{2}(\mathbf{x}-\mathbf{x}_t)^{T}\mathbf{H}_f(\mathbf{x}_t)(\mathbf{x}-\mathbf{x}_t) \qquad \mathbf{x}_{t+1} = \mathbf{x}_t - \eta\,\mathbf{H}_f(\mathbf{x}_t)^{-1}\nabla f(\mathbf{x}_t)
```

**Newton for logistic regression (Hesseova matrica); with L2**

```latex
\mathbf{w} \leftarrow \mathbf{w} - \mathbf{H}^{-1}\nabla E(\mathbf{w}|\mathcal{D}) \qquad \mathbf{H} = \boldsymbol\Phi^{T}\mathbf{S}\boldsymbol\Phi \qquad \mathbf{S} = \operatorname{diag}\Big(h(\mathbf{x}^{(i)})\big(1-h(\mathbf{x}^{(i)})\big)\Big)
```

```latex
\nabla E_R = \nabla E + \lambda\mathbf{w} \qquad \mathbf{H}_R = \mathbf{H} + \lambda\mathbf{I}
```

**Softmax, multinomial logistic regression (labels one-hot)**

```latex
\operatorname{softmax}_k(x_1,\dots,x_n) = \frac{\exp(x_k)}{\sum_j \exp(x_j)} \qquad h_k(\mathbf{x};\mathbf{W}) = \frac{\exp\big(\mathbf{w}_k^{T}\boldsymbol\phi(\mathbf{x})\big)}{\sum_j \exp\big(\mathbf{w}_j^{T}\boldsymbol\phi(\mathbf{x})\big)} = P(y=k|\mathbf{x})
```

```latex
P(\mathbf{y}|\boldsymbol\mu) = \prod_{k=1}^{K}\mu_k^{y_k} \qquad L = -\sum_{k=1}^{K} y_k \ln h_k(\mathbf{x};\mathbf{W}) \qquad \nabla_{\mathbf{w}_k} L = \big(h_k(\mathbf{x}) - y_k\big)\boldsymbol\phi(\mathbf{x})
```

**Generalized linear models (poopćeni linearni modeli)**

| Algorithm | Activation | Label distribution | Loss |
| --- | --- | --- | --- |
| Linear regression | Identity | Gaussian | Squared |
| Logistic regression | Sigmoid | Bernoulli | Cross-entropy |
| Multinomial logistic regression | Softmax | Categorical | Cross-entropy, K classes |

## 5. Support vector machine (P08, P09)

**Model (labels −1 and +1), margin (margina)**

```latex
h(\mathbf{x}) = \mathbf{w}^{T}\mathbf{x} + w_0 \qquad y = \operatorname{sgn}\big(h(\mathbf{x})\big) \qquad \text{margin} = \frac{1}{\|\mathbf{w}\|}
```

**Hard margin (tvrda margina), primal**

```latex
\operatorname{argmin}_{\mathbf{w},w_0} \frac{1}{2}\|\mathbf{w}\|^{2} \quad \text{s.t.} \quad y^{(i)}\big(\mathbf{w}^{T}\mathbf{x}^{(i)} + w_0\big) \geq 1, \quad i = 1,\dots,N
```

**Lagrange function and KKT conditions (general)**

```latex
\text{min } f(\mathbf{x}) \ \text{ s.t. } \ g_i(\mathbf{x}) \leq 0,\ h_i(\mathbf{x}) = 0 \qquad L(\mathbf{x},\boldsymbol\alpha,\boldsymbol\beta) = f(\mathbf{x}) + \sum_i \alpha_i g_i(\mathbf{x}) + \sum_i \beta_i h_i(\mathbf{x})
```

```latex
g_i(\mathbf{x}) \leq 0 \qquad h_i(\mathbf{x}) = 0 \qquad \alpha_i \geq 0 \qquad \alpha_i g_i(\mathbf{x}) = 0
```

```latex
\tilde{L}(\boldsymbol\alpha,\boldsymbol\beta) = \min_{\mathbf{x}} L(\mathbf{x},\boldsymbol\alpha,\boldsymbol\beta) \qquad \text{dual: } \max \tilde{L}(\boldsymbol\alpha,\boldsymbol\beta) \ \text{ s.t. } \ \alpha_i \geq 0
```

**Hard margin: Lagrange function, stationary point**

```latex
L(\mathbf{w},w_0,\boldsymbol\alpha) = \frac{1}{2}\|\mathbf{w}\|^{2} - \sum_{i=1}^{N}\alpha_i\Big\{y^{(i)}\big(\mathbf{w}^{T}\mathbf{x}^{(i)} + w_0\big) - 1\Big\}
```

```latex
\mathbf{w} = \sum_{i=1}^{N}\alpha_i y^{(i)}\mathbf{x}^{(i)} \qquad \sum_{i=1}^{N}\alpha_i y^{(i)} = 0
```

**Hard margin, dual**

```latex
\operatorname{argmax}_{\boldsymbol\alpha}\Big(\sum_{i=1}^{N}\alpha_i - \frac{1}{2}\sum_{i=1}^{N}\sum_{j=1}^{N}\alpha_i\alpha_j y^{(i)}y^{(j)}(\mathbf{x}^{(i)})^{T}\mathbf{x}^{(j)}\Big) \quad \text{s.t.} \quad \alpha_i \geq 0, \quad \sum_{i=1}^{N}\alpha_i y^{(i)} = 0
```

**Complementary slackness (komplementarna labavost): support vectors have α > 0**

```latex
\alpha_i\big(y^{(i)}h(\mathbf{x}^{(i)}) - 1\big) = 0
```

**Dual model, w0 from the support vectors S**

```latex
h(\mathbf{x}) = \sum_{i=1}^{N}\alpha_i y^{(i)}\mathbf{x}^{T}\mathbf{x}^{(i)} + w_0 \qquad w_0 = \frac{1}{|S|}\sum_{i\in S}\Big(y^{(i)} - \sum_{j\in S}\alpha_j y^{(j)}(\mathbf{x}^{(i)})^{T}\mathbf{x}^{(j)}\Big)
```

**Soft margin (meka margina), primal**

```latex
\operatorname{argmin}_{\mathbf{w},w_0,\boldsymbol\xi}\Big\{\frac{1}{2}\|\mathbf{w}\|^{2} + C\sum_{i=1}^{N}\xi_i\Big\} \quad \text{s.t.} \quad y^{(i)}\big(\mathbf{w}^{T}\mathbf{x}^{(i)} + w_0\big) \geq 1 - \xi_i, \quad \xi_i \geq 0
```

**Soft margin, dual: same objective, new constraints**

```latex
0 \leq \alpha_i \leq C \qquad \sum_{i=1}^{N}\alpha_i y^{(i)} = 0 \qquad \alpha_i = C - \beta_i \qquad \beta_i\xi_i = 0
```

**Slack variable (rezervna varijabla)**

| ξ | Position of the example |
| --- | --- |
| ξ = 0 | Correct side, on or outside the margin |
| 0 < ξ < 1 | Inside the margin, correct side |
| ξ = 1 | On the boundary |
| ξ > 1 | Wrong side |

**Hinge loss (gubitak zglobnice), SVM error**

```latex
L(y, h(\mathbf{x})) = \max\big(0, 1 - y\,h(\mathbf{x})\big) \qquad E(\mathbf{w}|\mathcal{D}) = \sum_{i=1}^{N}\max\big(0, 1 - y^{(i)}\mathbf{w}^{T}\mathbf{x}^{(i)}\big) + \frac{\lambda}{2}\|\mathbf{w}\|^{2}, \quad \lambda = \frac{1}{C}
```

**Platt scaling**

```latex
P(y=1|\mathbf{x}) = \sigma\big(a\,h(\mathbf{x}) + b\big)
```

**All loss functions, with s = y·wᵀφ(x) and labels −1 and +1**

| Loss | L(s) | Algorithm |
| --- | --- | --- |
| 0-1 | 1 if s < 0, else 0 | Ideal |
| Squared (kvadratni) | (1 − s)² | Classification by regression |
| Perceptron | max(0, −s) | Perceptron |
| Logistic (logistički) | ln(1 + exp(−s)), divided by ln 2 in the graph | Logistic regression |
| Hinge (zglobnica) | max(0, 1 − s) | SVM |

## 6. Kernel methods (P10)

**Kernel (jezgrena funkcija) and kernel trick (jezgreni trik)**

```latex
\kappa(\mathbf{x},\mathbf{x}') = \boldsymbol\phi(\mathbf{x})^{T}\boldsymbol\phi(\mathbf{x}') \qquad h(\mathbf{x}) = \sum_{i=1}^{N}\alpha_i y^{(i)}\kappa(\mathbf{x},\mathbf{x}^{(i)}) + w_0
```

```latex
\text{dual objective: } \sum_{i=1}^{N}\alpha_i - \frac{1}{2}\sum_{i=1}^{N}\sum_{j=1}^{N}\alpha_i\alpha_j y^{(i)}y^{(j)}\kappa(\mathbf{x}^{(i)},\mathbf{x}^{(j)})
```

**Linear, polynomial, Gaussian (RBF)**

```latex
\kappa = \mathbf{x}^{T}\mathbf{x}' \qquad \kappa = (\mathbf{x}^{T}\mathbf{x}' + 1)^{p} \qquad \kappa = \exp\Big(-\frac{\|\mathbf{x}-\mathbf{x}'\|^{2}}{2\sigma^{2}}\Big) = \exp\big(-\gamma\|\mathbf{x}-\mathbf{x}'\|^{2}\big), \quad \gamma = \frac{1}{2\sigma^{2}}
```

**Exponential, inverse quadratic, Mahalanobis**

```latex
\kappa = \exp\big(-\gamma\|\mathbf{x}-\mathbf{x}'\|\big) \qquad \kappa = \frac{1}{1+\|\mathbf{x}-\mathbf{x}'\|^{2}} \qquad \kappa = \exp\Big(-\frac{1}{2}(\mathbf{x}-\mathbf{x}')^{T}\boldsymbol\Sigma^{-1}(\mathbf{x}-\mathbf{x}')\Big)
```

**String kernel (c counts the substring s)**

```latex
\kappa(x,x') = \sum_{s\in A^{*}} c(s,x)\,c(s,x')
```

**Kernel machine (jezgreni stroj)**

```latex
\boldsymbol\phi(\mathbf{x}) = \big(1, \kappa(\mathbf{x},\boldsymbol\mu^{1}), \dots, \kappa(\mathbf{x},\boldsymbol\mu^{m})\big)
```

**Kernel matrix (jezgrena matrica), Mercer condition: K is positive semidefinite**

```latex
K_{ij} = \kappa(\mathbf{x}^{(i)},\mathbf{x}^{(j)}) \qquad \mathbf{K} = \boldsymbol\Phi\boldsymbol\Phi^{T} \qquad \mathbf{x}^{T}\mathbf{K}\mathbf{x} \geq 0
```

**Explicit map, example for n = 2**

```latex
\kappa(\mathbf{x},\mathbf{z}) = (\mathbf{x}^{T}\mathbf{z})^{2} \quad\Rightarrow\quad \boldsymbol\phi(\mathbf{x}) = (x_1^{2}, \sqrt{2}x_1x_2, x_2^{2})
```

**Operations that keep a kernel valid (κ1, κ2 are Mercer kernels)**

```latex
\alpha\kappa_1\ (\alpha > 0) \qquad f(\mathbf{x})\kappa_1(\mathbf{x},\mathbf{x}')f(\mathbf{x}') \qquad q(\kappa_1),\ q \text{ polynomial with positive coefficients} \qquad \exp(\kappa_1)
```

```latex
\kappa_1\big(\boldsymbol\phi(\mathbf{x}),\boldsymbol\phi(\mathbf{x}')\big) \qquad \kappa_1 + \kappa_2 \qquad \kappa_1\kappa_2
```
