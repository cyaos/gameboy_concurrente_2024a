# Project 01: Concurrent Web Server

The following project is about a program that simulates a concurrent and distributed web server. This server allows the use of 2 web applications, where given a series of numbers, it either calculate their Goldbach sums or their prime factorizations. The server must be able to accept and handle multiple connections concurrently.

# User Manual:

This program was designed to run in 64-bit Unix-like operating systems like GNU/Linux and Mac OS.

## Compilation of the Program:
1. Open a terminal

2. Navigate to the folder where the code is stored using the `cd` command:

```
cd path/to/folder
```

3. Type the following command to compile the source code:

```
make clean; make -j [number of cores your CPU contains]
```

## Program Execution:
In order to initialize the execution of the web server, type the following commands:

Default values:
```
# Port 8080 and number of connections as the ammount of CPU cores currently avaliable
./bin/project_1
```

Custom values using valid program arguments:
```
./bin/project_1 [port] [maxConnections]
```


## Web Apps Usage:

Once the server is running, type the following line in a web browser:
```
localhost:[port]/[web app]
```

### Factorization Web App:

Factorization Web App:
![Factorization Web App](./img/fact_menu.png)


Input:
![Factorization Web App Input](./img/fact_input.png)


Output:
![Factorization Web App Input](./img/fact_output.png)


### Goldbach Web App:

Goldbach Web App:
![Goldbach Web App](./img/goldbach_menu.png)


Input:
![Goldbach Web App Input](./img/goldbach_input.png)


Output:
![Goldbach Web App Output](./img/goldbach_output.png)


### Web app invalid request:

Invalid Request:
![ConcurrentWebServerDiagram](./img/invalid_request.png)


## Program Termination:

This program uses signals in order to stop its execution. Once all web apps windows are closed, type
`Ctrl + C` to send signal `SIGINT` to stop the producer-consumer chain and join threads and free resources
like allocated memory.


# Program Design:

[Design Document](design/design.md)


# Credits:

## GameBoy Group

- Josué Badilla Paredes
- Camila Farinas Ortega
- Marcelo Picado Leiva
- Elizabeth Huang Wu
