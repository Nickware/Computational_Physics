# Problem 4: Radioactive Decay Chain

The decay chain \(A\to B\), followed by the decay of \(B\), is described by

$$
\frac{dN_A}{dt}=-\frac{N_A}{\tau_A},
\qquad
\frac{dN_B}{dt}=\frac{N_A}{\tau_A}-\frac{N_B}{\tau_B}.
$$

The exercise does not specify initial populations or a time interval. Assume \(N_A(0)=100\), \(N_B(0)=0\), and integrate from \(t=0\) to \(t=10\,\mathrm{s}\). Set \(\tau_B=1\,\mathrm{s}\), compare \(\tau_A/\tau_B=0.5,\ 1,\ 2\), and use a fixed Euler step \(\Delta t=0.01\,\mathrm{s}\).

## Pseudocode

```pseudocode
NA_initial = 100.0
NB_initial = 0.0
tau_B = 1.0
t_final = 10.0
dt = 0.01
ratios = [0.5, 1.0, 2.0]
number_of_steps = t_final / dt

for each ratio in ratios:
    tau_A = ratio * tau_B
    NA = NA_initial
    NB = NB_initial
    save(time = 0.0, NA, NB, exact_NA = NA, exact_NB = NB)

    for step = 1 to number_of_steps:
        dNA_dt = -NA / tau_A
        dNB_dt = NA / tau_A - NB / tau_B
        NA = NA + dNA_dt * dt
        NB = NB + dNB_dt * dt
        time = step * dt

        exact_NA = NA_initial * exp(-time / tau_A)
        if tau_A == tau_B:
            exact_NB = NA_initial * (time / tau_A) * exp(-time / tau_A)
        else:
            exact_NB = NA_initial * tau_B / (tau_A - tau_B)
                        * (exp(-time / tau_A) - exp(-time / tau_B))

        save(time, NA, NB, exact_NA, exact_NB)

    report(ratio, final populations, maximum errors)
```

Both derivatives must be evaluated using the populations at the start of the step, then \(N_A\) and \(N_B\) are updated together with the explicit Euler method.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Set initial populations, tau_B, final time, dt, and ratios]
    B --> C{More ratios?}
    C -- No --> Z([End])
    C -- Yes --> D[Select ratio and calculate tau_A]
    D --> E[Reset NA and NB; save initial values]
    E --> F[Set step = 1]
    F --> G{step <= number_of_steps?}
    G -- Yes --> H[Calculate both derivatives from current populations]
    H --> I[Update NA and NB simultaneously with Euler]
    I --> J[Calculate time, exact populations, and errors; save data]
    J --> K[Increment step]
    K --> G
    G -- No --> L[Report maximum errors and final populations]
    L --> C
```

## Exact solution

For the selected initial conditions,

$$
N_A(t)=N_A(0)e^{-t/\tau_A}.
$$

When \(\tau_A\ne\tau_B\),

$$
N_B(t)=N_A(0)\frac{\tau_B}{\tau_A-\tau_B}
\left(e^{-t/\tau_A}-e^{-t/\tau_B}\right).
$$

When \(\tau_A=\tau_B=\tau\), the limit is

$$
N_B(t)=N_A(0)\frac{t}{\tau}e^{-t/\tau}.
$$

Comparing the numerical and analytical results shows how the intermediate population \(B\) depends on the ratio of the two decay time constants. The same step size is used for all ratios to make the comparison consistent.

## C++ implementation and Gnuplot

The [C++ program](problem_4.cpp) integrates the coupled equations with explicit Euler updates. It writes numerical and analytical values for each ratio, calculates the maximum error in each population, and generates a Gnuplot comparison image.

With the Distrobox environment from the [setup guide](README.md) active, run this from the `docs` directory:

```sh
make plot_4
```

This creates `problem_4.png`, `problem_4.gnuplot`, and `problem_4_ratio_*.dat`.
