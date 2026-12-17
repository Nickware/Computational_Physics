# Entorno de trabajo con Distrobox

Esta guía configura un entorno Linux reproducible para los ejercicios C++ de `chapter_1`, usando Distrobox, GSL y Gnuplot. La misma caja puede reutilizarse para otros problemas que dependan de estas tecnologías.

## 1. Requisitos en el sistema anfitrión

Instala Distrobox y Podman con el gestor de paquetes de tu distribución. Por ejemplo:

```sh
# Ubuntu o Debian
sudo apt update
sudo apt install distrobox podman

# Fedora
sudo dnf install distrobox podman

# Arch Linux
sudo pacman -S distrobox podman
```

Si Distrobox no está disponible en los repositorios de tu distribución, consulta su [guía oficial de instalación](https://distrobox.it/#installation). Estos comandos se ejecutan en el anfitrión, no dentro de la caja.

## 2. Crear la caja y montar el repositorio

Desde la raíz del repositorio, crea una caja Ubuntu 24.04 y monta el directorio actual en `/workspace/Computational_Physics`:

```sh
distrobox create \
  --name computational-physics \
  --image docker.io/library/ubuntu:24.04 \
  --volume "$PWD:/workspace/Computational_Physics:rw"
```

El montaje permite editar los archivos desde el anfitrión y ejecutar los programas dentro de la caja. Los datos y las gráficas generados también quedarán en el repositorio.

Entra en la caja:

```sh
distrobox enter computational-physics
```

## 3. Instalar C++, GSL, Make y Gnuplot

Los siguientes comandos se ejecutan dentro de la caja:

```sh
sudo apt-get update
sudo apt-get install -y build-essential libgsl-dev gnuplot-nox
```

`build-essential` proporciona el compilador C++ y Make; `libgsl-dev` incluye GSL y `gsl-config`; `gnuplot-nox` instala Gnuplot sin requerir un servidor gráfico, suficiente para generar PNG.

Comprueba las herramientas:

```sh
g++ --version
make --version
gsl-config --version
gnuplot --version
gnuplot -e "set terminal pngcairo; print 'pngcairo disponible'"
```

## 4. Compilar y ejecutar

Desde la caja, cambia al directorio `docs` del repositorio y ejecuta el objetivo de compilación y gráfica:

```sh
cd "/workspace/Computational_Physics/Nicholas J. Giordano/chapter_1/docs"
make plot
```

Esto compila `problem_1.cpp` con GSL, ejecuta la integración y luego llama a Gnuplot. Se crean `problem_1.png`, `problem_1.gnuplot` y los archivos de datos `problem_1_dt_*.dat` en el directorio `docs`.

Para compilar y generar la gráfica del problema 2:

```sh
make plot_2
```

Se crean `problem_2.png`, `problem_2.gnuplot` y los archivos de datos `problem_2_dt_*.dat`. El mismo entorno se reutiliza para ambos ejercicios.

Para compilar y generar la gráfica del problema 3:

```sh
make plot_3
```

Se crean `problem_3.png`, `problem_3.gnuplot` y los archivos de datos `problem_3_dt_*.dat`.

Para compilar y generar la gráfica del problema 4:

```sh
make plot_4
```

Se crean `problem_4.png`, `problem_4.gnuplot` y los archivos de datos `problem_4_ratio_*.dat`.

Para compilar y generar la gráfica del problema 5:

```sh
make plot_5
```

Se crean `problem_5.png`, `problem_5.gnuplot` y los archivos de datos `problem_5_initial_*.dat`.

Para compilar y generar la gráfica del problema 6:

```sh
make plot_6
```

Se crean `problem_6.png`, `problem_6.gnuplot` y los archivos de datos `problem_6_b*_dt_*.dat`.

También puedes ejecutar los pasos por separado:

```sh
make
./problem_1
gnuplot problem_1.gnuplot
```

Para eliminar los archivos generados por este ejercicio:

```sh
make clean
```

Al terminar, escribe `exit` para salir. La caja y los paquetes instalados permanecen disponibles; vuelve a entrar cuando quieras con `distrobox enter computational-physics`.
