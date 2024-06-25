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

void GoldbachWebApp::stop() {
  // Stop the production chain components:
  Element_t stopModels;
  //delete this -> URIqueue;
  //delete this -> procecedURIQueue;
  // Delete the models:

  for (uint64_t i = 0; i < this -> totalSolvers; i++) {
    this->models[i] -> getConsumingQueue() -> enqueue(stopModels);

  }  for (uint64_t i = 0; i < this -> totalSolvers; i++) {
    this -> models[i]-> waitToFinish();

    delete this -> models[i];
  }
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

std::vector<int64_t> GoldbachWebApp::getUserNumber(const std::string& URI) {
  std::string uri = URI;

  std::vector<int64_t> numberVec;

  // Regex for searching numbers in the URI:
  std::regex numberRegex("-?\\d+(?:\\.\\d+)?");

  // Searches all the matches:
  std::sregex_iterator it(uri.begin(), uri.end(), numberRegex);
  std::sregex_iterator end;

  // Goes over all the matches and store them in a vector:
  for (; it != end; ++it) {
    std::string matchStr = it -> str();
    int64_t number = std::stoll(matchStr);
    numberVec.push_back(number);
  }

  // Store this vector temp in the direction of the *vector recived:
  return numberVec;
}
