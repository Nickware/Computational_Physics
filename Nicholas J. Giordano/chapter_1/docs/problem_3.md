# Problem 3: Velocity-Dependent Drag

The velocity of the object obeys

$$
\frac{dv}{dt}=a-bv.
$$

The exercise specifies \(a=10\) and \(b=1\), but not an initial velocity or a time interval. To match the previous examples, assume \(v(0)=0\,\mathrm{m/s}\), integrate from \(t=0\) to \(t=10\,\mathrm{s}\), and use \(\Delta t=1.0,\ 0.5,\ 0.2,\ 0.1\,\mathrm{s}\).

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
        exact_velocity = (a / b) * (1 - exp(-b * time))
        error = v - exact_velocity
        save(dt, time, numerical_velocity = v,
             exact_velocity, error)

    report(dt, final_numerical_velocity = v,
           final_exact_velocity = (a / b) * (1 - exp(-b * t_final)))
```

## Diagrama de flujo

```mermaid
flowchart TD
    A([Inicio]) --> B[Definir a = 10, b = 1, v_initial = 0, t_final = 10 y dt_values]
    B --> C{¿Quedan valores de dt?}
    C -- No --> Z([Fin])
    C -- Sí --> D[Seleccionar dt y calcular number_of_steps = t_final / dt]
    D --> E[Reiniciar v = v_initial y guardar valores iniciales]
    E --> F[Definir step = 1]
    F --> G{¿step <= number_of_steps?}
    G -- Sí --> H[Actualizar v = v + (a - b * v) * dt]
    H --> I[Calcular tiempo, solución exacta y error; guardar datos]
    I --> J[Incrementar step]
    J --> G
    G -- No --> K[Reportar resultados finales]
    K --> C
```

## Solución exacta y velocidad terminal

Para \(v(0)=v_0\), la solución analítica es

$$
v(t)=\frac{a}{b}+\left(v_0-\frac{a}{b}\right)e^{-bt}.
$$

Con \(v_0=0\), \(a=10\) y \(b=1\):

$$
v(t)=10\left(1-e^{-t}\right)\,\mathrm{m/s}.
$$

La velocidad terminal se obtiene al imponer \(dv/dt=0\), por lo que \(v_{\mathrm{terminal}}=a/b=10\,\mathrm{m/s}\). A diferencia de los dos primeros ejercicios, Euler no es exacto para esta ecuación; reducir \(\Delta t\) debe acercar la solución numérica a la exacta.

## Código C++ con GSL y Gnuplot

El [programa C++](problem_3.cpp) integra la ecuación con el paso fijo Euler de GSL y compara cada resultado con la solución exacta. También escribe archivos de datos y crea un script de Gnuplot para mostrar las cuatro comparaciones.

Con el entorno Distrobox de la [guía de configuración](README.md) activo, ejecuta desde `docs`:

```sh
make plot_3
```

Se generan `problem_3.png`, `problem_3.gnuplot` y `problem_3_dt_*.dat`.
