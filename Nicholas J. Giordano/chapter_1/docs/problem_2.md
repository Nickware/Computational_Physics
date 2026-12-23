# Problem 2: Constant Horizontal Velocity

The position of an object moving with constant horizontal velocity is modeled by

$$
\frac{dx}{dt}=v,\qquad v=40\,\mathrm{m/s}.
$$

The exercise does not specify an initial position or a time interval. For this example, assume \(x(0)=0\,\mathrm{m}\) and integrate from \(t=0\) to \(t=10\,\mathrm{s}\). As in Problem 1, use step sizes \(\Delta t=1.0,\ 0.5,\ 0.2,\ 0.1\,\mathrm{s}\), each of which divides the interval evenly.

## Pseudocode

```pseudocode
v = 40.0
x_initial = 0.0
t_final = 10.0
dt_values = [1.0, 0.5, 0.2, 0.1]

for each dt in dt_values:
    number_of_steps = t_final / dt
    x = x_initial
    save(dt, time = 0.0, numerical_position = x,
         exact_position = x_initial, error = 0.0)

    for step = 1 to number_of_steps:
        x = x + v * dt
        time = step * dt
        exact_position = x_initial + v * time
        error = x - exact_position
        save(dt, time, numerical_position = x,
             exact_position, error)

    report(dt, final_numerical_position = x,
           final_exact_position = x_initial + v * t_final)
```

Euler's update is

$$
x_{n+1}=x_n+v\,\Delta t.
$$

After \(n\) steps,

$$
x_n=x_0+n v\,\Delta t=x_0+v t_n,
$$

which is the exact solution at each point on the time grid. The final position for these assumptions is \(x(10\,\mathrm{s})=400\,\mathrm{m}\); any tiny reported discrepancy is due to floating-point rounding.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Set v = 40, x_initial = 0, t_final = 10, and dt_values]
    B --> C{More dt values?}
    C -- No --> Z([End])
    C -- Yes --> D[Select dt and compute number_of_steps = t_final / dt]
    D --> E[Reset x = x_initial and save initial values]
    E --> F[Set step = 1]
    F --> G{step <= number_of_steps?}
    G -- Yes --> H[Update x = x + v * dt]
    H --> I[Compute time, exact position, and error; save results]
    I --> J[Increment step]
    J --> G
    G -- No --> K[Report final numerical and exact positions]
    K --> C
```

## C++ implementation with GSL and Gnuplot

The [C++ program](problem_2.cpp) uses GSL's fixed-step Euler routine for the four step sizes. It writes the numerical position, exact position, and error to data files, and creates a Gnuplot script for a \(2\times2\) comparison plot.

With the Distrobox environment from the [environment guide](README.md) active, run this from the `docs` directory:

```sh
make plot_2
```

This creates `problem_2.png`, `problem_2.gnuplot`, and `problem_2_dt_*.dat`.
