# Project 01: Concurrent Web Server

The following project is about a program that simulates a concurrent and distributed
web server. This server allows the use of 2 web applications, where given a series
of numbers, it either calculate their Goldbach sums or their prime factorizations.
The server must be able to accept and handle multiple connections concurrently.


# User Manual:

This program was designed to run in 64-bit Unix-like operating systems like
GNU/Linux and Mac OS.


## Compilation of the Program:

To compile the program, is necesary to have a modern version of G++ compiler
installed. For example `g++ (Debian 12.2.0-14) 12.2.0`.

To easy the compilation process, a make file is included. This file has some
defined rules to compile the program in different ways and also including tools.
There is more information about this topic at the end of this section.

To compile the program in a normal way, follow these steps:

1. Open a terminal

2. Navigate to the folder where the code is stored using the `cd` command:

```
cd path/to/folder
```

3. Type the following command to compile the source code:

```
make clean
make -j [number of cores your CPU contains]
```

The `-j` option allows to specify the maximum number of jobs (processes or threads)
that make can run simultaneously during the build process. By default, make will
execute a single job at a time, waiting for each command to finish before starting
the next one. However, when building large projects, this can lead to idle CPU
cores and slower build times. So allowing make to utilize multiple CPU cores can
speed up this process.

4. Compilation including extra tools:

The make file included has several rules defined to compile the program in
different ways. For example is possible to include the Google Sanitizers, such
as AddressSanitizer (asan), ThreadSanitizer (tsan), and MemorySanitizer (msan).
To get the most out of these tools, it
is also recommended to have a modern version of the Clang compiler installed
like `14.0.6`.

```
make clean

make -j [number of cores your CPU contains] asan
make -j [number of cores your CPU contains] tsan
make -j [number of cores your CPU contains] msan
```


## Program Execution:
In order to initialize the execution of the web server, the program must recieve
certain arguments.

- argv[0] = program name

- argv[1] = port that the server will connect to

- argv[2] = Max ammount of connection handlers that the program will use


If the user don't include any argument, the program will use the default ones:
```
# Port 8080 and number of connections as the ammount of CPU cores currently avaliable
./bin/project_1
```

Custom values using valid program arguments specified by the user:
```
./bin/project_1 [port] [maxConnections]
```


## Web Apps Usage:

Once the server is running, type the following line in a web browser:
```
localhost:[port]/[web app]
```

Is recommended to use a modern version of `Mozilla Firefox Extended Support Release`
web browser, like `115.11.0 esr (64-bit)`.

### Homepage:

Select the desired webapp.

![Homepage](./img/homepage.png)


### Factorization Web App:

Factorization Web App:
![Factorization Web App](./img/fact_menu.png)


Input:
![Factorization Web App Input](./img/fact_input.png)


Output:
![Factorization Web App Output](./img/fact_output.png)


### Goldbach Web App:

Goldbach Web App:
![Goldbach Web App](./img/goldbach_menu.png)


Input:
![Goldbach Web App Input](./img/goldbach_input.png)


Output:
![Goldbach Web App Output](./img/goldbach_output.png)


### Web app invalid request:

Invalid Request:
![Invalid Request](./img/invalid_request.png)


## Program Termination:

This program uses signals in order to stop its execution. Once all web apps windows
are closed, type `Ctrl + C` to send signal `SIGINT` to stop the producer-consumer
chain and join threads and free resources like allocated memory.


# Program Design:

[Design Document](design/design.md)


# Concurrency Tests:

Given that the web server has a better concurrent design, a higher response rate
can be expected in a stress test using a tool like `httperf`.

To test the improved server response rate, the `httperf` parameters can be
incremented, like the total of requests per connection (`--num-call`) or the rate
of requests per minute (`--rate`).


## Phase 1.1 Results:

...


## Phase 1.2 Results:

...


# Credits:

## GameBoy Group:

- Josué Badilla Paredes
- Camila Farinas Ortega
- Marcelo Picado Leiva
- Elizabeth Huang Wu


-IC - 2024 / 24a
