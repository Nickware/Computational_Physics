# A First Numerical Problem

## Exercises

1. The velocity of a freely falling object near Earth's surface is described by

   $$\frac{dv}{dt}=-g,$$

   where \(v\) is the velocity and \(g=9.8\,\mathrm{m/s^2}\) is the acceleration due to gravity. Write a program that uses the Euler method to calculate \(v(t)\).

   Assume that the initial velocity is zero, so the object starts from rest, and solve for \(t=0\) to \(t=10\,\mathrm{s}\). Repeat the calculation using several different time steps, and compare the results with the exact solution

   $$v(t)=v(0)-gt.$$

   Verify numerically that the Euler method gives the exact result for this case, and prove it analytically.

   See the [pseudocode, flowchart, and C++ implementation with Gnuplot for Problem 1](docs/problem_1.md).

2. The position of an object moving horizontally with constant velocity \(v\) is described by

   $$\frac{dx}{dt}=v.$$

   Assuming \(v=40\,\mathrm{m/s}\), use the Euler method to find \(x(t)\). Compare the numerical result with the exact solution

   $$x(t)=x(0)+vt.$$

   See the [pseudocode, flowchart, and C++ implementation with Gnuplot for Problem 2](docs/problem_2.md).

3. Frictional force commonly increases as an object's velocity increases. For example, a parachute produces air drag larger than that which would normally occur without the parachute.

   Consider the simple model

   $$\frac{dv}{dt}=a-bv,$$

   where \(a\) and \(b\) are constants. One may interpret \(a\) as an applied acceleration, such as gravity, and \(b\) as a friction coefficient. The friction term is negative for \(b>0\), so it opposes the motion and increases in magnitude as velocity increases.

   Use the Euler method to solve for \(v(t)\), using \(a=10\) and \(b=1\). The velocity should approach a constant value at long times; this value is the terminal velocity.

   See the [pseudocode, flowchart, and C++ implementation with Gnuplot for Problem 3](docs/problem_3.md).

4. Consider a radioactive-decay problem involving nuclei of types \(A\) and \(B\), with populations \(N_A(t)\) and \(N_B(t)\). Type \(A\) nuclei decay into type \(B\) nuclei, and type \(B\) nuclei also decay:

   $$\frac{dN_A}{dt}=-\frac{N_A}{\tau_A},$$

   $$\frac{dN_B}{dt}=\frac{N_A}{\tau_A}-\frac{N_B}{\tau_B},$$

   where \(\tau_A\) and \(\tau_B\) are the decay time constants for nuclei \(A\) and \(B\), respectively. Use the Euler method to solve these coupled equations for \(N_A(t)\) and \(N_B(t)\). Explore the behavior for different values of the ratio \(\tau_A/\tau_B\).

   See the [pseudocode, flowchart, and C++ implementation with Gnuplot for Problem 4](docs/problem_4.md).

5. Consider nuclei of types \(A\) and \(B\), but suppose that nuclei of type \(A\) decay into type \(B\), while nuclei of type \(B\) decay into type \(A\). The corresponding rate equations are

   $$\frac{dN_A}{dt}=-\frac{N_A}{\tau}+\frac{N_B}{\tau},$$

   $$\frac{dN_B}{dt}=\frac{N_A}{\tau}-\frac{N_B}{\tau},$$

   where both transitions are characterized by the same time constant \(\tau\). Solve this system using the Euler method for \(N_A(t)\) and \(N_B(t)\).

   Use different initial conditions, such as \(N_A(0)=100\) and \(N_B(0)=0\), and take \(\tau=1\,\mathrm{s}\). Show that the numerical results reach a steady state in which \(N_A\) and \(N_B\) remain constant. In this state, the derivatives should satisfy

   $$\frac{dN_A}{dt}=\frac{dN_B}{dt}=0.$$

   See the [pseudocode, flowchart, and C++ implementation with Gnuplot for Problem 5](docs/problem_5.md).

6. Population-growth problems often give rise to first-order rate equations. For example,

   $$\frac{dN}{dt}=aN-bN^2$$

   may describe how the number of individuals in a population, \(N\), varies with time. The term \(aN\) represents births, while \(-bN^2\) represents deaths. The quadratic death term reflects the fact that food and other resources become harder to find as the population grows.

   First solve the logistic equation with \(b=0\) using the Euler method, and compare the numerical result with the exact solution

   $$N(t)=N(0)e^{at}.$$

   Then solve the equation with \(a=10\) and \(b=3\). Give an intuitive explanation of the results.

   See the [pseudocode, flowchart, and C++ implementation with Gnuplot for Problem 6](docs/problem_6.md).
