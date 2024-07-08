# Project 02 - Heat Transfer Simulation:

The following project is about a program that simulates heat transfer to a plate
of a specific material. The goal is to to find the moment where it reaches thermal
equilibrium.


# User Manual:

This program was designed to run in 64-bit Unix-like operating systems like
`GNU/Linux` and `Mac OS`.


## Program Build / Compilation:

To compile the program, is necesary to have a modern version of `G++` compiler
installed. For example `g++ (Debian 12.2.0-14) 12.2.0`.

To easy the compilation process, a make file is included. This file has some
defined rules to compile the program. There is more information about this topic
at the end of this section.

**Steps:**

1. Open a terminal

2. Navigate to the folder where the code is stored using the `cd` command:

```
cd path/to/folder
```

3. Type the following commands to compile the source code:

```
make clean

make
```

4. Compilation including extra tools:

The make file included has several rules defined to compile the program in
different ways. For example is possible to include the `Google Sanitizers`, such
as AddressSanitizer (`asan`), ThreadSanitizer (`tsan`), and MemorySanitizer
(`msan`). To get the most out of these tools, it is also recommended to have a
modern version of the `Clang` compiler installed like `14.0.6`.

```
make clean

make asan
make msan
make tsan
```


## Program Execution / Run:
In order to initialize the execution of the program, it must recieve a certain
number of arguments.

- argv[0] = program name

- argv[1] = job path / input file(s)

- argv[2] = total of execution threads (optional)


```
./bin/project_2 ./tests/job001/job001.txt 2

Using argv[2] 2 as total_threads.
```


If the user don't include the thirds argument (`argv[2]`), the program will use
the number of CPU cores available at the moment the program will start its execution.

```
./bin/project_2 ./tests/job001/job001.txt

Using current CPU cores available as total_threads.
```


# Profiling:

Profilling is an useful method to determine which code regions use more resources
like CPU power in a program. Normally there is a relationship, where from the 100%
of the code, a 10% takes more resources than the 90% left. In this case we used
`Callgrind` from the `Valgrind` tool set to measure stats in the serial version of
the program to probe information and have a better idea of what exactly we must
optimize in our parallel version.

```
make clean

make debug  # Include the source code in the executable file (-g flag).

valgrind --tool=callgrind --separate-threads=yes ./bin/proyect_2 ./tests/...
```

`Valgrind` generate a report in a date base, so in orden to understand the data, is necesaary
to visualize it. Fortunately, for this purpose there is a tool called `KCachegrind`.

In a terminal in the same directory where the files `callgrind.out.6615` and
`callgrind.out.6615-01` where generated, type the following command:

```
kcachegrind &
```

![KCachegrind report][kcachegrind.png]


As we can see, from all the regions of the code, `updateCell` and `updatePlate`
are the ones that stays more time in the execution stack and execute more instructions.
These are great candidates to be optimized.


# Performance Analysis:

Due that there are two implementations of the program, one serial and other
parallel that use the technology `Open Mp`, is interesting to compare both
versions in terms of performance during their execution. Using a large test case
for both versions, we measurured the execution time in a slave node in the Arenal
computer cluster.

We used the `perf` tool for this purpose, because it gives relevant and useful
information about the execution of the programs.


## Results:

### Serial version:

**Time elapsed:** 215.611879465 seconds


### Parallel verson:

**Time elapsed:** 164.883566091 seconds


As we can see, the parallel version had a faster execution time than the serial
version, which indicates that indeed there was a performance improvement.

## Speed up (S):

```
S = T serial / T parallel
S = 215.61 / 164.89 = 1.31
```

# Efficiency (E):

```
E = speed up / workers
E = 1.31 / 4 = 0.32
```


# Credits:

## GameBoy Group:

- Josué Badilla Paredes
- Camila Farinas Ortega
- Marcelo Picado Leiva
- Elizabeth Huang Wu

-IC - 2024 / 24a
