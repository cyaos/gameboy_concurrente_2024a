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


```
# Running the program with 4 threads:
./bin/project_1 8080 4
```


`Httperf` parameters:

```
httperf --server localhost --port 8080 --uri /fact/fact?number=123+456+789+152 --num-conns 600 --rate 100 --num-call 3 --timeout 1
```


## Phase 1.1 Results:

```
Total: connections 600 requests 1800 replies 1800 test-duration 5.991 s

Connection rate: 100.1 conn/s (10.0 ms/conn, <=1 concurrent connections)
Connection time [ms]: min 0.8 avg 1.1 max 8.4 median 1.5 stddev 0.4
Connection time [ms]: connect 0.0
Connection length [replies/conn]: 3.000

Request rate: 300.4 req/s (3.3 ms/req)
Request size [B]: 94.0

Reply rate [replies/s]: min 300.0 avg 300.0 max 300.0 stddev 0.0 (1 samples)
Reply time [ms]: response 0.4 transfer 0.0
Reply size [B]: header 104.0 content 1263.0 footer 0.0 (total 1367.0)
Reply status: 1xx=0 2xx=1800 3xx=0 4xx=0 5xx=0

CPU time [s]: user 1.63 system 4.36 (user 27.1% system 72.8% total 99.9%)
Net I/O: 428.6 KB/s (3.5*10^6 bps)

Errors: total 0 client-timo 0 socket-timo 0 connrefused 0 connreset 0
Errors: fd-unavail 0 addrunavail 0 ftab-full 0 other 0
```


## Phase 1.2 Results:

```
Total: connections 600 requests 1800 replies 1800 test-duration 5.992 s

Connection rate: 100.1 conn/s (10.0 ms/conn, <=2 concurrent connections)
Connection time [ms]: min 1.1 avg 1.7 max 17.7 median 1.5 stddev 1.0
Connection time [ms]: connect 0.0
Connection length [replies/conn]: 3.000

Request rate: 300.4 req/s (3.3 ms/req)
Request size [B]: 94.0

Reply rate [replies/s]: min 300.0 avg 300.0 max 300.0 stddev 0.0 (1 samples)
Reply time [ms]: response 0.6 transfer 0.0
Reply size [B]: header 50.0 content 1263.0 footer 0.0 (total 1313.0)
Reply status: 1xx=0 2xx=1800 3xx=0 4xx=0 5xx=0

CPU time [s]: user 1.59 system 4.40 (user 26.5% system 73.5% total 99.9%)
Net I/O: 412.8 KB/s (3.4*10^6 bps)

Errors: total 0 client-timo 0 socket-timo 0 connrefused 0 connreset 0
Errors: fd-unavail 0 addrunavail 0 ftab-full 0 other 0
```


# Credits:

## GameBoy Group:

- Josué Badilla Paredes
- Camila Farinas Ortega
- Marcelo Picado Leiva
- Elizabeth Huang Wu


-IC - 2024 / 24a
