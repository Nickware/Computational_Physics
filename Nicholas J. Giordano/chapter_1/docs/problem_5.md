# Problem 5: Reversible Transitions Between Two Populations

The populations of types \(A\) and \(B\) change according to

$$
\frac{dN_A}{dt}=-\frac{N_A}{\tau}+\frac{N_B}{\tau},
\qquad
\frac{dN_B}{dt}=\frac{N_A}{\tau}-\frac{N_B}{\tau}.
$$

Use \(\tau=1\,\mathrm{s}\) and integrate from \(t=0\) to \(t=10\,\mathrm{s}\), with \(\Delta t=0.01\,\mathrm{s}\). To compare different initial conditions while keeping the total population fixed, use \((N_A(0),N_B(0))=(100,0), (0,100), (50,50)\).

## Pseudocode

```pseudocode
tau = 1.0
t_final = 10.0
dt = 0.01
initial_conditions = [(100, 0), (0, 100), (50, 50)]
number_of_steps = t_final / dt

for each (NA_initial, NB_initial) in initial_conditions:
    NA = NA_initial
    NB = NB_initial
    total = NA_initial + NB_initial
    difference_initial = NA_initial - NB_initial
    save(time = 0, NA, NB, exact_NA = NA, exact_NB = NB)

    for step = 1 to number_of_steps:
        dNA_dt = (-NA + NB) / tau
        dNB_dt = (NA - NB) / tau
        NA = NA + dNA_dt * dt
        NB = NB + dNB_dt * dt
        time = step * dt

        difference = difference_initial * exp(-2 * time / tau)
        exact_NA = total / 2 + difference / 2
        exact_NB = total / 2 - difference / 2
        save(time, NA, NB, exact_NA, exact_NB, NA + NB)

    report(final populations, steady_state = total / 2 for each type)
```

Both derivatives must be evaluated using the populations at the start of the step, then the two populations are updated together with the explicit Euler method.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Set tau = 1, t_final = 10, dt = 0.01, and initial conditions]
    B --> C{More initial conditions?}
    C -- No --> Z([End])
    C -- Yes --> D[Load initial NA and NB; compute total and initial difference]
    D --> E[Save initial populations]
    E --> F[Set step = 1]
    F --> G{step <= number_of_steps?}
    G -- Yes --> H[Calculate both derivatives from current NA and NB]
    H --> I[Update NA and NB simultaneously with Euler]
    I --> J[Calculate exact populations and total; save results]
    J --> K[Increment step]
    K --> G
    G -- No --> L[Report final populations and steady-state values]
    L --> C
```

## Exact solution and steady state

Adding the two rate equations gives

$$
\frac{d}{dt}(N_A+N_B)=0,
$$

so the total population \(S=N_A+N_B\) is conserved. The population difference \(D=N_A-N_B\) obeys

$$
\frac{dD}{dt}=-\frac{2D}{\tau}.
$$

Thus, for arbitrary initial values,

$$
N_A(t)=\frac{S}{2}+\frac{D(0)}{2}e^{-2t/\tau},
\qquad
N_B(t)=\frac{S}{2}-\frac{D(0)}{2}e^{-2t/\tau}.
$$

As \(t\) increases, the difference decays to zero and both populations approach \(S/2\). For the selected examples, \(S=100\), so the steady state is \(N_A=N_B=50\). The equal initial condition is already at steady state.

## C++ implementation with GSL and Gnuplot

The [C++ program](problem_5.cpp) integrates the two coupled equations with GSL's fixed-step Euler method. It writes numerical populations, exact populations, and the total population for each initial condition, then generates a Gnuplot script comparing the solutions.

With the Distrobox environment from the [setup guide](README.md) active, run this from `docs`:

```sh
make plot_5
```

This creates `problem_5.png`, `problem_5.gnuplot`, and `problem_5_initial_*.dat`.
