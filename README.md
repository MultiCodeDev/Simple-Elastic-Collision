# Simple Elastic Collision Simulation

## Table of Contents

1. <a href=#intro>Intro</a>
1. <a href=#demo>Demo</a>
2. <a href=#necessary>Pre-requisites</a>
3. <a href=#torun>How To Run</a>
4. <a href=#logic>Simulation Logic</a>
5. <a href=#extra>Extra</a>

----

<h1 id="intro">Intro</h1>

This is a program that simulates an elastic or inelastic collision between two balls in the x-dimension. Both balls start with an inital velocity and it changes along with the kinetic energies upon collision between each other or with the walls bounded by the program window. 

Elastic mode means that energy is conserved, so their total energies shouldn't change. (Apart from slight floating point error) 

Inelastic mode means that energy is lost due to some external force, in this simulation 2% of the energy of a ball is lost upon a collision. (Thus it slows down slightly if bouncing off a wall, etc.)

There are 3 buttons that change the mass of the first ball. There are also 3 buttons to start, pause and reset the positions of the balls.

I encourage you to try all the values and experiment (you can change modes and mass in the middle of the simulation). 

----

<h1 id="demo">Demo</h1>

![](assets/sim_demo.gif)

![](assets/button_demo.gif)

----

<h1 id="necessary">Pre-Requisites</h1>

1. You will need a C++ compiler that can run C++20 such as GCC, G++, MSVC, Clang, etc. On Windows you can install MinGW or Visual Studio, on Mac you can install XCode or Command Line Tools, and on Linux you can install G++.

1. You will need to have CMake installed. You can go to their website to see how to download it on your system: <https://cmake.org/download/>

1. This program uses the [Raylib](https://github.com/raysan5/raylib) library. By default I have set it to automatically download version 5.5 as a dependency if you do not have the same version or have it all, however if you already have it installed in your system, you can change the version to match the one you have in this line in the CMakeLists.txt file:

        set(RAYLIB_VERSION 5.5)


---

<h1 id="torun">How To Run</h1>

1. Download this as a zip folder and unzip it or clone the repository

2. Open the project in your terminal or command line and in the root folder, type the command:

        cmake -S . -B build
    This will create the build directory that will store the executable file. If you do not have Raylib installed, then it will download the specified version here.

3. Then type in the command:

        cmake --build build
    This will compile all the necessary files and create an executable file. If you did not have raylib installed, you will see the necessary library files being compiled as well.

4. Then run the program from the root folder:

        ./build/collisions
    Note that the executable is named `collisions` and it is stored in the `build` folder

    Also, you can run the executable from your finder or file explorer program by double clicking it.

--------

<h1 id="logic">Simulation Logic</h1>

The balls move along the x-axis following the formula:

>$$x_f = x_i + v_x (Δt)$$

with `Δt` being fixed around 0.01667s at 60 FPS.

When the balls collide, their momentums change using the formulas:

> 1. $$m_1v_{1ix} + m_2v_{2ix} = m_1v_{1fx} + m_2v_{2fx}$$

> 2. $$\frac{1}{2}m_1v_{1ix}^2 + \frac{1}{2}m_2v_{2ix}^2 = \frac{1}{2}m_1v_{1fx}^2 + \frac{1}{2}m_2v_{2fx}^2 + \Delta W

where the first equation represents the conservation of momentum and the second equation represents the change in kinetic energy.

In an elastic collision, $$\Delta W = 0$$

Therefore energy is conserved. Which you can see in the simulation as the total energy should remain the same after many collisions. (Apart from small floating point errors due to machine error)

In an inelastic collision, $$\Delta W \neq 0$$

Some inelastic collisions cause materials to stick together, however for this simulation, the balls keep bouncing off each other and the collisions cause the total energy of each ball to lose 2% of their Kinetic Energy

-------

<h1 id="extra">Extra</h1>

Their is a scale added to the dimensions to make the simulation appear more realistic, (i.e The initial 20m/s velocity is scaled to appear fast yet observable relative to the viewer).