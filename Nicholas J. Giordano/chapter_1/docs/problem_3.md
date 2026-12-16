# Problem 3: Velocity-Dependent Drag

The object's velocity follows

$$
\frac{dv}{dt}=a-bv.
$$

The exercise specifies \(a=10\) and \(b=1\), but does not give an initial velocity or a time interval. To match the preceding examples, assume \(v(0)=0\,\mathrm{m/s}\), integrate from \(t=0\) to \(t=10\,\mathrm{s}\), and use \(\Delta t=1.0,\ 0.5,\ 0.2,\ 0.1\,\mathrm{s}\).

## Pseudocode

```pseudocode
a = 10.0
b = 1.0
v_initial = 0.0
t_final = 10.0
dt_values = [1.0, 0.5, 0.2, 0.1]

for each dt in dt_values:
    number_of_steps = t_final / dt
    v = v_initial
    save(dt, time = 0.0, numerical_velocity = v,
         exact_velocity = v_initial, error = 0.0)

    for step = 1 to number_of_steps:
        v = v + (a - b * v) * dt
        time = step * dt
        exact_velocity = (a / b) + (v_initial - a / b) * exp(-b * time)
        error = v - exact_velocity
        save(dt, time, numerical_velocity = v,
             exact_velocity, error)

    report(dt, final_numerical_velocity = v,
           final_exact_velocity = (a / b) + (v_initial - a / b)
                                  * exp(-b * t_final))
```

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Set a = 10, b = 1, v_initial = 0, t_final = 10, and dt_values]
    B --> C{More dt values?}
    C -- No --> Z([End])
    C -- Yes --> D[Select dt and calculate number_of_steps]
    D --> E[Reset v = v_initial and save initial values]
    E --> F[Set step = 1]
    F --> G{step <= number_of_steps?}
    G -- Yes --> H[Update v = v + (a - b * v) * dt]
    H --> I[Calculate time, exact velocity, and error; save results]
    I --> J[Increment step]
    J --> G
    G -- No --> K[Report final numerical and exact velocities]
    K --> C
```

## Exact solution and terminal velocity

For \(v(0)=v_0\), the analytical solution is

$$
v(t)=\frac{a}{b}+\left(v_0-\frac{a}{b}\right)e^{-bt}.
$$

With \(v_0=0\), \(a=10\), and \(b=1\),

$$
v(t)=10\left(1-e^{-t}\right)\,\mathrm{m/s}.
$$

The terminal velocity follows from setting \(dv/dt=0\), giving \(v_{\mathrm{terminal}}=a/b=10\,\mathrm{m/s}\). Unlike Problems 1 and 2, Euler's method is not exact for this equation; decreasing \(\Delta t\) should bring the numerical solution closer to the analytical solution.

## C++ implementation and Gnuplot

The [C++ program](problem_3.cpp) implements Euler's update directly for each time step, compares the results with the exact solution, writes data files, and creates a Gnuplot script for four step-size comparisons.

With the Distrobox environment from the [setup guide](README.md) active, run this from the `docs` directory:

```sh
make plot_3
```

This creates `problem_3.png`, `problem_3.gnuplot`, and `problem_3_dt_*.dat`.
