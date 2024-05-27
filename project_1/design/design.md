# Program Design:

## Code Design:

Given a base code of a program that simulates a serial web server, the objective of this project is to modify it and implement a concurrent and distributed one.

All implementations and functionalities were coded in C++, to use the Object-Oriented Programming Paradigm. Also, the code follows the Model-View-Controller software design pattern, to develop interfaces that divides the related program logic into three main interconnected elements. This pattern handles the user interactions with the program and promotes the creation of reusable code.

## Concurrent Design:

Applying the product-consumer pattern, a production chain is put into use that highlights the starting point and concurrence of the program.

The main thread (only producer) enqueue Sockets that must be consumed be a determined number of HttpConnectionHandlers (secondary threads). Each one manages HttpRequests and HttpResponses to create Web Apps and get results with each model/solver.

![ConcurrentWebServerDiagram](ConcurrentWebServerDiagram.svg)


## Analysis Document:

[Analysis Document](../readme.md)
