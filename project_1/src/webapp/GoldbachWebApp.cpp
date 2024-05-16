// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>

#include "GoldbachWebApp.hpp"
#include "Queue.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"

GoldbachWebApp::GoldbachWebApp() {
}

GoldbachWebApp::~GoldbachWebApp() {
}

void GoldbachWebApp::start() {
  // TODO(you): Start producers, consumers, assemblers...
}

void GoldbachWebApp::stop() {
  // TODO(you): Stop producers, consumers, assemblers...
}

bool GoldbachWebApp::handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) {
  // If the home page was asked:
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/goldbach") {
    return this -> serveHomepage(httpRequest, httpResponse);
  }

  // If the request starts with "goldbach/" is for this web app:
  if (httpRequest.getURI().rfind("/goldbach/goldbach", 0) == 0) {
    return this -> serveGoldbach(httpRequest, httpResponse);
  }

  // Unrecognized request:
  return false;
}

// TODO(you): Fix code redundancy in the following methods:

bool GoldbachWebApp::serveHomepage(HttpRequest& httpRequest
  , HttpResponse& httpResponse) {
  (void) httpRequest;

  // Set HTTP response metadata (headers):
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // Build the body of the response:
  std::string title = "Goldbach Conjecture";

  httpResponse.body() << "<!DOCTYPE html>\n"
    << "<html lang=\"en\">\n"
    << "  <meta charset=\"ascii\"/>\n"
    << "  <title>" << title << "</title>\n"
    << "  <style>body {font-family: monospace}</style>\n"
    << "  <h1>" << title << "</h1>\n"
    << "  <form method=\"get\" action=\"/goldbach/goldbach\">\n"
    << "    <label for=\"number\">Number</label>\n"

    // TODO(you) el input hay que cambiarlo por uno de tipo texto, ya que de
    // número sólo permite un único input, mientras que texto más inputs.
    << "    <input type=\"number\" name=\"number\" required/>\n"
    << "    <button type=\"submit\">Goldbach</button>\n"
    << "  </form>\n"
    << "</html>\n";

  // Send the response to the client (user agent):
  return httpResponse.send();
}

bool GoldbachWebApp::serveGoldbach(HttpRequest& httpRequest
  , HttpResponse& httpResponse) {
  (void)httpRequest;

  // Set HTTP response metadata (headers):
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // If a number was asked in the form "/goldbach/1223"
  // or "/goldbach?number=1223"
  // TODO(you): URI can be a multi-value list, e.g: 100,2784,-53,200771728
  // TODO(you): Use arbitrary precision for numbers larger than int64_t.
  // TODO(you): Modularize this method.
  std::smatch matches;
  std::regex inQuery("^/goldbach/goldbach(/|\\?number=)(\\d+)$");
  // Ésta expresión regular es complicada, se puede hacer una combinación de
  // manejo de strings y de expresiones regulares.
  // Lo bueno de las expresiones regulares es que identifican fácilmente
  // solicitudes maliciosas a diferencia del manejo de strings que no.
  // Hacer solo manejo de strings es complicado ya que se deben manejar muchos
  // casos distintos.
  if (std::regex_search(httpRequest.getURI(), matches, inQuery)) {
    assert(matches.length() >= 3);
    const int64_t number = std::stoll(matches[2]);

    // TODO(you): Goldbach must not be done by goldbach threads.
    // Build the body of the response.

    // Todo lo necesario para crear el HTML ya esta incluido aquí.
    std::string title = "Goldbach conjecture of " + std::to_string(number);
    httpResponse.body() << "<!DOCTYPE html>\n"  // Operator "<<" overloaded.
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
      << "  <h1>" << title << "</h1>\n"
      << "  <h2>200</h2>\n"
      << "  <p>200 = 2<sup>3</sup> 5<sup>2</sup></p>\n"
      << "  <h2 class=\"err\">-3</h2>\n"
      << "  <p>-3: invalid number</p>\n"
      << "  <h2>13</h2>\n"
      << "  <p>-13 is prime</p>\n"
      << "  <hr><p><a href=\"/\">Back</a></p>\n"
      << "</html>\n";
  } else {
    // Build the body for an invalid request:
    std::string title = "Invalid request";
    httpResponse.body() << "<!DOCTYPE html>\n"
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
      << "  <h1 class=\"err\">" << title << "</h1>\n"
      << "  <p>Invalid request for goldbach conjecture</p>\n"
      << "  <hr><p><a href=\"/\">Back</a></p>\n"
      << "</html>\n";
  }

  // Send the response to the client (user agent):
  return httpResponse.send();
}
