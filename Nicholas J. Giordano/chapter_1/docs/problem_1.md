# Problem 1: Free Fall with Euler's Method

The model for the vertical velocity is

$$
\frac{dv}{dt}=-g,\qquad v(0)=0,\qquad g=9.8\,\mathrm{m/s^2}.
$$

The negative sign means the vertical coordinate is positive upward, so a falling object's velocity is negative. This is velocity, not speed (which is nonnegative).

## Pseudocode

The selected step sizes divide the 10-second interval evenly. For each step size, the algorithm resets the initial velocity, advances exactly to \(t=10\,\mathrm{s}\), and records the numerical and exact velocities for comparison.

```pseudocode
g = 9.8
t_final = 10.0
dt_values = [1.0, 0.5, 0.2, 0.1]

for each dt in dt_values:
    number_of_steps = t_final / dt
    v = 0.0
    save(dt, time = 0.0, numerical_velocity = v,
         exact_velocity = 0.0, error = 0.0)

    for step = 1 to number_of_steps:
        v = v - g * dt
        time = step * dt
        exact_velocity = -g * time
        error = v - exact_velocity
        save(dt, time, numerical_velocity = v,
             exact_velocity, error)

    report(dt, final_numerical_velocity = v,
           final_exact_velocity = -g * t_final)
```

The Euler update is

$$
v_{n+1}=v_n-g\,\Delta t.
$$

After \(n\) steps, \(t_n=n\Delta t\), so

$$
v_n=v_0-ng\,\Delta t=v_0-gt_n.
$$

This is the exact solution at every point on the time grid. Therefore the error should be zero mathematically; a program may report a very small nonzero error due to floating-point rounding.

## C++ implementation with GSL and Gnuplot

The [C++ program](problem_1.cpp) uses GSL's fixed-step Euler routine to integrate the differential equation for each step size. It writes one data file per step size, including the numerical solution, exact solution, and error. It also creates a Gnuplot script that plots all four comparisons in a \(2\times2\) layout.

Gnuplot is a plotting program rather than a C++ library, so the program generates a `.gnuplot` script and the Makefile invokes the Gnuplot executable after the C++ program runs.

Requirements: a C++ compiler, GSL development files (including `gsl-config`), GNU Make, and Gnuplot. From this directory, run:

For a reusable Linux setup in Distrobox, see the [environment guide](README.md).

```sh
make plot
```

This builds and runs the program, then creates `problem_1.png`. To build and run the steps separately:

```sh
make
./problem_1
gnuplot problem_1.gnuplot
```

Use `make clean` to remove the executable and generated data and image files.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Set g = 9.8, t_final = 10, and dt_values]
    B --> C{More dt values?}
    C -- No --> Z([End])
    C -- Yes --> D[Select dt and compute number_of_steps = t_final / dt]
    D --> E[Reset v = 0 and save initial values]
    E --> F[Set step = 1]
    F --> G{step <= number_of_steps?}
    G -- Yes --> H[Update v = v - g * dt]
    H --> I[Compute time, exact velocity, and error; save results]
    I --> J[Increment step]
    J --> G
    G -- No --> K[Report final numerical and exact velocities]
    K --> C
```
