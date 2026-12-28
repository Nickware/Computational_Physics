# A First numerical problem

## exercises

1. The velocity of a freely falling object near Earth's surface is described by the equation

   ![img](file:////tmp/wps-jntorresr/ksohtml/wpsrPig2e.jpg?lastModify=1798418576)-g (1.8)

   where v is the velocity and g = 9.8 m/s^2 is the acceleration due to gravity. Write a program that employs the Euler method to compute the solution to (1.8); that is, calculate v as a function of t. For simplicity, assume that the initial velocity is zero——that is, the object starts from rest——and calculate the solution for times t = 0 to t = 10 s. Repeat the calculation for several different values of the time step, and compare the results with the exact solution to (1.8). It turns out that for this case the Euler method gives the exact result. Verify this with your numerical results and prove it analytically.-g (1.8)

   where v is the velocity and g = 9.8 m/s^2 is the acceleration due to gravity. Write a program that employs the Euler method to compute the solution to (1.8); that is, calculate v as a function of t. For simplicity, assume that the initial velocity is zero——that is, the object starts from rest——and calculate the solution for times t = 0 to t = 10 s. Repeat the calculation for several different values of the time step, and compare the results with the exact solution to (1.8). It turns out that for this case the Euler method gives the exact result. Verify this with your numerical results and prove it analytically.

2. The position of an object moving horizontally with a constant velocity, v, is described by the equation

   ​																![img](file:////tmp/wps-jntorresr/ksohtml/wpsXSD1hq.jpg)-v (1.9)

    Assuming that the velocity is a constant, say v = 40 m/s, use the Euler method to solve (1.9) for x as a function of time. Compare your result with the exact solution.

3. It is often the case that the frictional force on an object will increase as the object moves faster A fortunate example of this is a parachutist; the role of the parachute is to produce a frictional force due to air drag, which is larger than would normally be the case without the parachute. The physics of air drag will be discussed in more detail in the next chapter. Here we consider a very simple example in which the frictional force depends on the velocity. Assume that the velocity of an object obeys an equation of the form

   ​														![img](file:////tmp/wps-jntorresr/ksohtml/wpsb09vmz.jpg)a-bv (1.10) 

​		where a and b are constants. You could think of a as coming from an applied force, such as gravity, while b arises from friction. Note that the 		frictional force is negative (we assume that b > O), so that it opposes the motion, and that it increases in magnitude as the velocity increases. Use the Euler method to solve (1.10) for v as a function of time. A convenient choice of parameters is a = 10 and b = 1. You should find that v approaches a constant value at long times; this is called the terminal velocity.

4. Consider a radioactive decay problem involving two types of nuclei, A and B, with populations NA(t) and NB (t). Suppose that type A nuclei decay to form type B nuclei, which then also decay, according to the differential equations 

   ​																								![img](file:////tmp/wps-jntorresr/ksohtml/wpss7EKuk.jpg) 

   (1.11)

   ​																								![img](file:////tmp/wps-jntorresr/ksohtml/wpswQeXHu.jpg)  

   where tA and tB are the decay time constants for each type of nucleus. Use the Euler method to solve these coupled equations for NA and NB as functions of time. Explore the behavior found for different values of the ratio ta/τB.

5. Consider again a decay problem with two types of nuclei A and B, but now suppose that nuclei of type A decay into ones of type B, while nuclei of type B decay into ones of type A. The corresponding rate equations are then 

   ​																								![img](file:////tmp/wps-jntorresr/ksohtml/wpsnNlFLf.jpg) 

   (1.12)

   ​																								![img](file:////tmp/wps-jntorresr/ksohtml/wpsHahCLw.jpg) 

    where for simplicity we have assumed that the two types of decay are characterized by the same time constant, t. Solve this system of equations for the numbers of nuclei, NA and NB, as functions of time. Consider different initial conditions, such as NA = 100, NB = 0, etc., and take t = 1 s. Show that your numerical results are consistent with the idea that the system reaches a steady state in which NA and Ng are constant. In such a steady state, the time derivatives d NA/dt and d Nn/dt should vanish.

6. Population growth problems often give rise to rate equations that are first order. For example, the equation

   ​																								![img](file:////tmp/wps-jntorresr/ksohtml/wpslbv22K.jpg) (1.13)

   might describe how the number of individuals in a population, N, varies with time. Here the first term a N corresponds to the birth of new members, while the second term —b N2 corresponds to deaths. The death term is proportional to N2 to allow for the fact that food will become harder to find when the population N becomes large. Begin by solving (1.13) with b = 0 using the Euler method, and compare your numerical result with the exact solution. Then solve (1.13) with a = 10, b = 3. Give an intuitive explanation of your results.

​														



