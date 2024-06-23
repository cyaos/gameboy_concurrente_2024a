// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#include <string>

#include "HttpApp.hpp"

HttpApp::HttpApp():
Consumer() {
  this -> createOwnQueue();
}

void HttpApp::start(uint64_t totalSolvers) {
  (void) totalSolvers;
  // Default base class implementation, does nothing.
}

void HttpApp::stop() {
  // Default base class implementation, does nothing.
}

bool HttpApp::overallHomePage(HttpRequest& httpRequest
  , HttpResponse& httpResponse) {
  (void) httpRequest;

    // Set HTTP response metadata (headers):
    httpResponse.setHeader("Server", "AttoServer v1.1");
    httpResponse.setHeader("Content-type", "text/html; charset=ascii");

    // Build the body of the response:
    std::string title = "HOMEPAGE";

    httpResponse.body() << "<!DOCTYPE html>\n"
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
      << "  <h1 class=\"err\">" << title << "</h1>\n"
      << "  <p>Choose an application to use below!</p>\n"
      << "  <ol>\n"
      << "  <li><a href=\"/fact\">Factorization</a></li>\n"
      << "  <li><a href=\"/goldbach\">Goldbach Conjecture</a></li>\n"
      << "  </ol>\n"
      << "</html>\n";

    // Send the response to the client (user agent):
    return httpResponse.send();
}

void HttpApp::setAppKey(std::string appKey) {
  this -> appKey = appKey;
}

std::string HttpApp::getAppKey() const {
  return this -> appKey;
}

void HttpApp::setSolvedQueue(Queue<Element_t>* solvedQueue) {
  this -> solvedQueue = solvedQueue;
}

void HttpApp::setSender(Sender* sender) {
  this -> sender = sender;
}
