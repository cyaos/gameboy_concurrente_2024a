# Project 02 - Heat Transfer Simulation:

The following project is about a program that simulates heat transfer to a plate
of a specific material. The goal is to to find the moment where it reaches thermal
equilibrium. First we must create a serial version, so then we can apply the profiling
method to optimize it making parallel some region of the codes using the `Open MP`.
technology.


# User Manual:

This program was designed to run in 64-bit Unix-like operating systems like
`GNU/Linux` and `Mac OS`.


## Program Design:

[Design Document](./design/design.md)


## Program Build / Compilation:

To compile the program, is necesary to have a modern version of `G++` compiler
installed. For example `g++ (Debian 12.2.0-14) 12.2.0`.

To easy the compilation process, a make file is included. This file has some
defined rules to compile the program. There is more information about this topic
at the end of this section.

if using a computer cluster like Arenal, compile and distribute work in the master
node, and run processess on slave nodes.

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

If using the Arenal cluster, use the included `Make` file. Make sure that the file
included `XC=mpic+`

```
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


Arenal Cluster:

Remember to previsuly setup the MPI config file to assign and map workload to each
slave node.
```
#!/bin/bash

### Execution file of jobs of slurm(queue system)

#SBATCH --overcommit          # Run more jobs than the defined in SLURM nodes
#SBATCH -J test               # Job name
#SBATCH -o job.%j.out         # Name of stdout output file (%j expands to jobId)
#SBATCH -N 2                  # Total number of nodes requested
#SBATCH -n 8                  # Total number of mpi tasks requested
#SBATCH -t 01:00:00           # Run time (hh:mm:ss) - 30 min
#SBATCH -p normal              # Partition to use, can be: debug, normal

# Launch MPI-based executable

prun ./bin/project_2 ./tests/job002/job002.txt program_commands_and_args
```


Finally run:
```
batch-job.mpi
```


# Performance Analysis - (Serial and Open MP):

Due that there are two implementations of the program, one serial and other
parallel that use the technology `Open MP`, is interesting to compare both
versions in terms of performance during their execution. Using a large test case
for both versions, we measured the execution time in a slave node in the Arenal
computer cluster.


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

## Efficiency (E):

```
E = speed up / total threads
E = 1.31 / 4 = 0.32
```


## Graphic:

![serial-omp_graphic](./img/serial-omp_graphic.png)


# Performance Analysis - (Open MP and MPI):

To verify if there was a performance improvement in the program, the development
team tested it in the Arenal Computer Cluster.

## Distributed Version (MPI):

Here we measured performance running the program in all the available slave nodes
in the cluster. We created as much procecces as processor cores in it. We only
created one thread in each process.

### Speed Up (S):

```
S = 325.989 / 170.975 = 1.91
```

## Efficiency (E):

```
E = 1.91 / 4 = 0.48
```


## Hybrid Version (Open MP + MPI):

Here we measured performance running the program in all the available slave nodes
in the cluster. We created one process for each slave node and as much execution
threads as processor cores available.


### Speed Up (S):

```
S = 325.989 / 101.36 = 3.22
```


## Efficiency (E):

```
E = 3.22 / 4 = 0.805
```


## Performance Discussion:

After measuring each test run of the program, we can we can have various conclusions
about the results obtained. We got a better performace times in the distributed versions
of the progra, this because now it is running in more machines, so now it has more resoruces
like CPU power. Comparing the pure MPI version and the hybrid one, we got better results
in the latter. This happens because now the program is using both MPI and Open MP technologies
to calculate the results, so there is more parallelism during its execution.


## Graphic:

![Versions comparison](./img/compare.png)

# Credits:

## GameBoy Group:

- Josué Badilla Paredes
- Camila Farinas Ortega
- Marcelo Picado Leiva
- Elizabeth Huang Wu

-IC - 2024 / 24a
