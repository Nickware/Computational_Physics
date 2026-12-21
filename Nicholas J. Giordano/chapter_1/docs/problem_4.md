# Problem 4: Radioactive Decay Chain

The decay chain \(A\to B\), followed by the decay of \(B\), is described by

$$
\frac{dN_A}{dt}=-\frac{N_A}{\tau_A},
\qquad
\frac{dN_B}{dt}=\frac{N_A}{\tau_A}-\frac{N_B}{\tau_B}.
$$

To make the unspecified initial conditions and time interval concrete, assume \(N_A(0)=100\), \(N_B(0)=0\), and integrate from \(t=0\) to \(t=10\,\mathrm{s}\). Fix \(\tau_B=1\,\mathrm{s}\) and compare \(\tau_A/\tau_B=0.5,\ 1,\ 2\). Use a fixed Euler step \(\Delta t=0.01\,\mathrm{s}\).

## Pseudocódigo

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
```

## Diagrama de flujo

```mermaid
flowchart TD
    A([Inicio]) --> B[Definir poblaciones iniciales, tau_B, tiempo final, dt y ratios]
    B --> C{¿Quedan ratios?}
    C -- No --> Z([Fin])
    C -- Sí --> D[Seleccionar ratio y calcular tau_A]
    D --> E[Reiniciar NA y NB; guardar valores iniciales]
    E --> F[Definir step = 1]
    F --> G{¿step <= number_of_steps?}
    G -- Sí --> H[Calcular dNA/dt y dNB/dt con las poblaciones actuales]
    H --> I[Actualizar NA y NB simultáneamente con Euler]
    I --> J[Calcular tiempo, soluciones exactas y errores; guardar datos]
    J --> K[Incrementar step]
    K --> G
    G -- No --> L[Reportar errores máximos y resultados]
    L --> C
```

Las dos actualizaciones de Euler usan las poblaciones del comienzo del paso:

$$
N_{A,n+1}=N_{A,n}-\frac{N_{A,n}}{\tau_A}\Delta t,
\qquad
N_{B,n+1}=N_{B,n}+
\left(\frac{N_{A,n}}{\tau_A}-\frac{N_{B,n}}{\tau_B}\right)\Delta t.
$$

## Solución exacta

Para las condiciones iniciales elegidas,

$$
N_A(t)=N_A(0)e^{-t/\tau_A}.
$$

Si \(\tau_A\ne\tau_B\),

$$
N_B(t)=N_A(0)\frac{\tau_B}{\tau_A-\tau_B}
\left(e^{-t/\tau_A}-e^{-t/\tau_B}\right).
$$

Cuando \(\tau_A=\tau_B=\tau\), la solución toma el límite

$$
N_B(t)=N_A(0)\frac{t}{\tau}e^{-t/\tau}.
$$

Comparar estos resultados con Euler permite observar cómo cambia la población intermedia \(B\) con la razón de las constantes de decaimiento. El paso fijo se mantiene igual en los tres casos para que la comparación entre razones sea directa.

## Código C++ con GSL y Gnuplot

El [programa C++](problem_4.cpp) integra las dos ecuaciones como un sistema acoplado con el paso fijo Euler de GSL. Genera datos numéricos y exactos para cada razón, calcula el error máximo de cada población y crea una gráfica de Gnuplot.

Con el entorno Distrobox de la [guía de configuración](README.md) activo, ejecuta desde `docs`:

```sh
make plot_4
```

Se generan `problem_4.png`, `problem_4.gnuplot` y `problem_4_ratio_*.dat`.
