// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#include "GoldbachWebApp.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Queue.hpp"

GoldbachWebApp::GoldbachWebApp() {}

GoldbachWebApp::~GoldbachWebApp() {}

void GoldbachWebApp::start(uint64_t totalSolvers) {
  // Start the production chain components:
  this -> totalSolvers = totalSolvers;

  this -> URIqueue = new Queue<HttpPackage_t>();
  this -> uriAnalyzer.setConsumingQueue(this -> URIqueue);

  this -> procecedURIQueue = new Queue<Element_t>();
  this -> uriAnalyzer.setProducingQueue(this -> procecedURIQueue);

  this -> uriAnalyzer.startThread();

  this -> models = std::vector<GoldbachModel*>();

  for (size_t i = 0; i < this -> totalSolvers; i++) {
    // Create a new fact model pointer:
    GoldbachModel* newModelPtr = new GoldbachModel();
    newModelPtr -> setConsumingQueue(this -> procecedURIQueue);
    newModelPtr -> setProducingQueue(this -> solvedQueue);
    models.push_back(newModelPtr);
  }


  for (size_t i = 0; i < this -> totalSolvers; i++) {
    this -> models[i] -> startThread();
  }
}

/*void GoldbachWebApp::stop() {
  // Stop the production chain components:
<<<<<<< HEAD
  delete this -> URIqueue;
  delete this -> procecedURIQueue;

  this -> uriAnalyzer.waitToFinish();

  // Wait threads:
  for (uint64_t i = 0; i < this -> totalSolvers; i++) {
    this -> models[i] -> waitToFinish();
  }

=======
  Element_t stopModels;
  //delete this -> URIqueue;
  //delete this -> procecedURIQueue;
>>>>>>> c5e22dcc97ea18da9977926a90e16425d3674125
  // Delete the models:

  for (uint64_t i = 0; i < this -> totalSolvers; i++) {
    this->models[i] -> getConsumingQueue() -> enqueue(stopModels);

  }  for (uint64_t i = 0; i < this -> totalSolvers; i++) {
    this -> models[i]-> waitToFinish();

    delete this -> models[i];
  }
}*/

/*
void GoldbachWebApp::stop() {
  HttpPackage_t stopURI;  // Stop condition of URI.
  this -> uriAnalyzer.getConsumingQueue() -> enqueue(stopURI);
  this -> uriAnalyzer.waitToFinish();

  // Wait threads:
  for (uint64_t i = 0; i < this -> totalSolvers; i++) {
    this -> models[i] -> waitToFinish();
  }

  Element_t stopModels;  // Stop the production chain components.

  // Delete the models:

  for (uint64_t i = 0; i < this -> totalSolvers; i++) {
    this -> models[i] -> getConsumingQueue() -> enqueue(stopModels);

  }

  for (uint64_t i = 0; i < this -> totalSolvers; i++) {
    this -> models[i] -> waitToFinish();
    delete this -> models[i];
  }

  delete this -> URIqueue;
  delete this -> procecedURIQueue;
}*/

void GoldbachWebApp::stop() {
  HttpPackage_t stopURI;

  this -> uriAnalyzer.getConsumingQueue() -> enqueue(stopURI);

  // Stop the production chain components:
  Element_t stopModels;

  // Delete the models:

  for (uint64_t i = 0; i < this -> totalSolvers; i++) {
    this -> models[i] -> getConsumingQueue() -> enqueue(stopModels);

  }

  for (uint64_t i = 0; i < this -> totalSolvers; i++) {
    this -> models[i] -> waitToFinish();

    delete this -> models[i];
  }

  delete this -> URIqueue;
  delete this -> procecedURIQueue;
}


bool GoldbachWebApp::handleHttpRequest(HttpRequest& httpRequest,
                                  HttpResponse& httpResponse, bool dispatch) {
  (void) dispatch;

  // If the home page was asked:
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/goldbach") {
    return this -> serveHomepage(httpRequest, httpResponse);
  }

  // If the request starts with "goldbach/" is for this web app:
  if (httpRequest.getURI().rfind("/goldbach/goldbach", 0) == 0) {
    return true;
  }

  // If the request starts with "/" it shows the main home page
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/") {
    return this -> overallHomePage(httpRequest, httpResponse);
  }

  // Unrecognized request:
  return false;
}

int GoldbachWebApp::run() {
  this -> consumeForever();
  return EXIT_SUCCESS;
}

void GoldbachWebApp::consume(HttpPackage_t package) {
    uriAnalyzer.getConsumingQueue() -> enqueue(package);

  // TODO(any): implement the rest.
}

bool GoldbachWebApp::serveHomepage(HttpRequest& httpRequest,
      HttpResponse& httpResponse) {
  (void) httpRequest;

  // Set HTTP response metadata (headers):
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // Build the body of the response:
  std::string title = "Goldbach Conjecture";

  httpResponse.body()
      << "<!DOCTYPE html>\n"
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace}</style>\n"
      << "  <h1>" << title << "</h1>\n"
      << "  <form method=\"get\" action=\"/goldbach/goldbach\">\n"
      << "    <label for=\"number\">Number</label>\n"
      << "    <input type=\"text\" name=\"number\" required/>\n"
      << "    <button type=\"submit\">Goldbach</button>\n"
      << "  </form>\n\n"
      << "  <p><a href=\"/\">Homepage</a></p>\n"
      << "</html>\n";

  // Send the response to the client (user agent):
  return httpResponse.send();
}
