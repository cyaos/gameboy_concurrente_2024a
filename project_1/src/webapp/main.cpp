// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0
// Serial web server's initial code for parallelization.

#ifdef WEBSERVER

#include "HttpServer.hpp"
#include "FactWebApp.hpp"
#include "GoldbachWebApp.hpp"
#include "../model/FactModel.hpp"
#include "../model/GoldbachModel.hpp"

int main(int argc, char* argv[]) {
  // Create the web application(s) and model(s) instances:
  FactWebApp factWebApp;
  FactModel factModel;

  GoldbachWebApp goldbachWebApp;
  GoldbachModel goldbachModel;

  // Register the web application(s) to the web server:
  HttpServer::getInstance().chainWebApp(&factWebApp);
  HttpServer::getInstance().chainModel(&factModel);

  HttpServer::getInstance().chainWebApp(&goldbachWebApp);
  HttpServer::getInstance().chainModel(&goldbachModel);

  return HttpServer::getInstance().run(argc, argv);  // Run the web server.
}

#endif  // WEBSERVER
