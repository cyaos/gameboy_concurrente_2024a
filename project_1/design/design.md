# Design - Phase 1.2:


## Code Design:

Given a base code of a program that simulates a serial web server, the objective
of this project is to modify it and implement a concurrent and distributed one.

All implementations and functionalities were coded in `C++` (C++17 Standard), to
use the Object-Oriented Programming Paradigm. The code follows the Model-View-Controller
software design pattern, to develop interfaces that divides the related program
logic into three main interconnected elements. This pattern handles the user
interactions with the program and promotes the creation of reusable code.

Using classes and inheritance, various components and concepts of networking
were abstracted and simulated. The product-consumer pattern was also used,
abstracting its componentes like producers, consumers and assemblers to mention
a few. More information about this topic can be found in the next section.


## Phase 1.2 Design:

The goal of phase `1.2` is to modify the design implememted in phase `1.1` in order
to prevent the program from making aggressive and unbalanced consumption of the
machine's resources. This modification consists of making the web application
concurrent, so that it can control the number of threads that actually consume
CPU in the calculation of Goldbach sums or prime factorization so that these do
not exceed the number of processor cores available in the system and to better
balance the workload between execution threads.

The new design creates a team of as many calculators as there are CPU cores
available in the system.


![ConcurrentWebServerDiagram](WebServerDiagram2.svg)


## MPI Design:

![MPI Design](ServidorWeb_MPI.svg)


## Analysis Document:

[Analysis Document](../readme.md)
