# Distrobox Development Environment

This guide sets up a reusable Linux environment for the C++ exercises in `chapter_1`, using Distrobox and Gnuplot. The same container can be reused for all examples.

## 1. Host Requirements

Install Distrobox and Podman with your distribution's package manager. For example:

```sh
# Ubuntu o Debian
sudo apt update && sudo apt install distrobox podman

# Fedora
sudo dnf install distrobox podman

# Arch Linux
sudo pacman -S distrobox podman
```

If Distrobox is not available in your distribution's repositories, see the [official installation guide](https://distrobox.it/#installation). Run these commands on the host, not inside the container.

## 2. Create the Container and Mount the Repository

From the repository root, create an Ubuntu 24.04 container and mount the current directory at `/workspace/Computational_Physics`:

```sh
distrobox create \
  --name computational-physics \
  --image docker.io/library/ubuntu:24.04 \
  --volume "$PWD:/workspace/Computational_Physics:rw"
```

The mount lets you edit files on the host and run programs inside the container. Generated data and plots are also saved in the repository.

Enter the container:

```sh
distrobox enter computational-physics
```

## 3. Install C++, Make, and Gnuplot

Run the following commands inside the container:

```sh
sudo apt-get update
sudo apt-get install -y build-essential gnuplot-nox
```

`build-essential` provides the C++ compiler and Make. `gnuplot-nox` installs Gnuplot without requiring a graphical server and is sufficient for generating PNG files.

Verify the tools:

```sh
g++ --version
make --version
gnuplot --version
gnuplot -e "set terminal pngcairo; print 'pngcairo is available'"
```

## 4. Build and Run

From inside the container, change to the repository's `docs` directory and run the build-and-plot target:

```sh
cd "/workspace/Computational_Physics/Nicholas J. Giordano/chapter_1/docs"
make plot
```

This compiles and runs the C++ program, then invokes Gnuplot. It creates `problem_1.png`, `problem_1.gnuplot`, and `problem_1_dt_*.dat` in `docs`.

To build and plot Problem 2:

```sh
make plot_2
```

This creates `problem_2.png`, `problem_2.gnuplot`, and `problem_2_dt_*.dat`.

To build and plot Problem 3:

```sh
make plot_3
```

This creates `problem_3.png`, `problem_3.gnuplot`, and `problem_3_dt_*.dat`.

To build and plot Problem 4:

```sh
make plot_4
```

This creates `problem_4.png`, `problem_4.gnuplot`, and `problem_4_ratio_*.dat`.

To build and plot Problem 5:

```sh
make plot_5
```

This creates `problem_5.png`, `problem_5.gnuplot`, and `problem_5_initial_*.dat`.

To build and plot Problem 6:

```sh
make plot_6
```

This creates `problem_6.png`, `problem_6.gnuplot`, and `problem_6_b*_dt_*.dat`.

You can also run the build, simulation, and plot separately:

```sh
make
./problem_1
gnuplot problem_1.gnuplot
```

To remove generated executables, data, scripts, and plots:

```sh
make clean
```

Type `exit` when finished. The container and installed packages remain available; re-enter it later with `distrobox enter computational-physics`.
