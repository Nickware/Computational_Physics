# Problem 6: Population Growth with a Limiting Term

The population \(N(t)\) follows the rate equation

$$
\frac{dN}{dt}=aN-bN^2.
$$

The first part sets \(b=0\). The second uses \(a=10\) and \(b=3\). Since the problem does not specify the initial population or time interval, use \(N(0)=1\) and integrate from \(t=0\) to \(t=1\,\mathrm{s}\). Use step counts \(n=10,20,50,100\), giving \(\Delta t=0.1,0.05,0.02,0.01\,\mathrm{s}\). This interval keeps the exponential-growth values manageable while allowing comparison of step-size effects.

## Pseudocode

```pseudocode
a = 10.0
N_initial = 1.0
t_final = 1.0
step_counts = [10, 20, 50, 100]
models = [b = 0.0, b = 3.0]

for each b in models:
    for each number_of_steps in step_counts:
        dt = t_final / number_of_steps
        N = N_initial
        save(time = 0, numerical_N = N, exact_N = N, error = 0)

        for step = 1 to number_of_steps:
            dN_dt = a * N - b * N * N
            N = N + dN_dt * dt
            time = step * dt

            if b == 0:
                exact_N = N_initial * exp(a * time)
            else:
                carrying_capacity = a / b
                exact_N = carrying_capacity /
                          (1 + (carrying_capacity / N_initial - 1)
                               * exp(-a * time))

            error = N - exact_N
            save(time, numerical_N = N, exact_N, error)

        report(b, dt, final numerical_N, final exact_N, maximum error)
```

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Set a = 10, N_initial = 1, t_final = 1, step_counts and b values]
    B --> C{More b values?}
    C -- No --> Z([End])
    C -- Yes --> D[Select b]
    D --> E{More step counts?}
    E -- No --> F[Report results for this b]
    F --> C
    E -- Yes --> G[Set dt = t_final / number_of_steps and reset N]
    G --> H[Save initial value]
    H --> I[Set step = 1]
    I --> J{step <= number_of_steps?}
    J -- Yes --> K[Calculate dN/dt = a*N - b*N*N]
    K --> L[Update N with the Euler method]
    L --> M[Calculate time, exact N, and error; save results]
    M --> N[Increment step]
    N --> J
    J -- No --> O[Report final value and maximum error]
    O --> E
```

Euler's update is

$$
N_{n+1}=N_n+\left(aN_n-bN_n^2\right)\Delta t.
$$

## Exact solutions and interpretation

For \(b=0\), the equation describes unrestricted exponential growth:

$$
N(t)=N(0)e^{at}.
$$

For \(a=10\) and \(b=3\), the exact solution is logistic:

$$
N(t)=\frac{K}{1+\left(\frac{K}{N(0)}-1\right)e^{-at}},
\qquad K=\frac{a}{b}=\frac{10}{3}.
$$

When \(N\) is small, the \(aN\) growth term dominates. As \(N\) increases, the opposing \(bN^2\) term becomes more important, and the population approaches the carrying capacity \(K\). At \(N=K\), the net growth rate is zero.

## C++ implementation with GSL and Gnuplot

The [C++ program](problem_6.cpp) integrates both models with GSL's fixed-step Euler method for each step size, compares the results with the exact solutions, and generates a Gnuplot comparison image.

With the Distrobox environment from the [setup guide](README.md) active, run this from `docs`:

```sh
make plot_6
```

This creates `problem_6.png`, `problem_6.gnuplot`, and `problem_6_b*_dt_*.dat`.
