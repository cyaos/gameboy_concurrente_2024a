// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
// Serial web server's initial code for parallelization.

#ifdef WEBSERVER

#include "HttpServer.hpp"
#include "FactWebApp.hpp"
#include "../model/FactModel.hpp"
// #include "GoldbachWebApp.hpp"

#include <signal.h>  // NOLINT

void handle_sigint(int signal) {
  // Al utilizar singleton, la instancia del servidor va a ser estática y se va
  // a poder llamar desde cualquier punto en el código.
  // Llamar a la instancia del servidor e indicarle stop listening.
  // Así se van a enviar condiciones de parada a todos los consumidores.
  printf("Caught signal %d\n\n", signal);
}

// TODO(you): Register a signal handler for Ctrl+C and stop the server.
// TODO(you): Make your signal handler to print the thread id running it.

/// Start the web server execution:
int main(int argc, char* argv[]) {
  // Create the web application(s) instances:
  FactWebApp factWebApp;
  FactModel factModel;
  // GoldbachWebApp goldbachWebApp;

  // Register the web application(s) to the web server:
  HttpServer::getInstance().chainWebApp(&factWebApp);
  HttpServer::getInstance().chainModel(&factModel);
  // HttpServer::getInstance().chainWebApp(&GoldbachWebApp);

  return HttpServer::getInstance().run(argc, argv);  // Run the web server.
}

#endif  // WEBSERVER
