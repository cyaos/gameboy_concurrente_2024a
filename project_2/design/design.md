# Phase 2.2 - Design:

We designed the program using the procedural programming paradigm. We used the
`C++` (C++17 Standard) programming language to code the project. Each functionality
is programmed in a specific procedure, that can be called when needed. To
the programop, we decided to use `Open MP` to process multiple threads in parallel.
A dynamic mapping was used because of the changing nature of each of the jobs to
process.


In order to run the program in a distributed environment like the Arenal Computer
Cluster, the work team implemented distribution functionalities using the
`Message Passing Interface` (`MPI`) technology. The idea is to improve even further
the performance of the program created for phase 2.1.


# MPI Proccess Dynamic Mapping:

In this topic, we decided to stay under our deciciones made in proyect 1.2. To
map all MPI processes to their respective node, we use a dynamic mapping strategy.
All clalculations can be seen in the main function and also in pseudocode. We
use this type of mapping because of the changing nature of the jobs the program has
to process.


# Profiling:

To optimize the program, we used Profilling, an useful method to determine which
code regions use more resources like CPU power in a program. Normally there is
a relationship, where from the 100% of the code, a 10% takes more resources than
the 90% left. In this case we used `Callgrind` from the `Valgrind` tool set to
measure stats in the serial version of the program to probe information and have
a better idea of what exactly we must optimize in our parallel version.

```
make clean

make debug  # Include the source code in the executable file (-g flag).

valgrind --tool=callgrind --separate-threads=yes ./bin/proyect_2 ./tests/...
```

`Valgrind` generate a report in a date base, so in orden to understand the data,
is necessary to visualize it. Fortunately, for this purpose there is a tool called
`KCachegrind`.

In a terminal in the same directory where the files `callgrind.out.6615` and
`callgrind.out.6615-01` where generated, type the following command:

```
kcachegrind &
```

![KCachegrind report](kcachegrind.png)


As we can see, from all the regions of the code, `updateCell` and `updatePlate`
are the ones that stays more time in the execution stack and execute more instructions.
These are great candidates to be optimized.


# Analysis Document:

[Analysis Document](../readme.md)
