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
  // std::cout << "Started uri thread" << std::endl;

  this -> models = std::vector<GoldbachModel*>();

  // Organizer* organizer = new Organizer(solved, this -> totalSolvers);
  // remember to delete

  // Queue<Element_t>** queueRegisterArray =
  //     new Queue<Element_t>*[totalSolvers];  // remember to delete

  // for (size_t i = 0; i < this->totalSolvers; ++i) {
  //   queueRegisterArray[i] = new Queue<Element_t>();  // remember to delete
  //   organizer->registerRedirect(i, queueRegisterArray[i]);
  // }

  for (size_t i = 0; i < this -> totalSolvers; i++) {
    // Create a new fact model pointer:
    GoldbachModel* newModelPtr = new GoldbachModel();
    newModelPtr -> setConsumingQueue(this -> procecedURIQueue);
    newModelPtr -> setProducingQueue(this -> solvedQueue);
    models.push_back(newModelPtr);
  }

  // this -> organizer -> startThread();

  // TODO(any) arreglo de senders de tamano maxIDs
  // Sender* sender = new Sender();  // consuming queue is set until some
  // request
  //  is finished procesing
  // sender->

  for (size_t i = 0; i < this -> totalSolvers; i++) {
    this -> models[i] -> startThread();
    // std::cout << "Started model thread" << std::endl;
  }
}

void GoldbachWebApp::stop() {
  // Stop the production chain components:
  delete this -> URIqueue;
  delete this -> procecedURIQueue;

  //  delete this -> solvedQueue;
  //  delete this -> organizer;

  // Delete the models:
  for (uint64_t i = 0; i < this -> totalSolvers; i++) {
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
  //std::vector<int64_t> inputs = getUserNumber(httpPackage.httpRequest.getURI());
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

bool GoldbachWebApp::serveGoldbach(HttpRequest& httpRequest,
      HttpResponse& httpResponse) {
  (void) httpRequest;

  // int64_t sumCount, a, b, c = 0;

  // Set the headers:
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  try {
    // Saves a vector with the input made by the user:
    // std::vector<int64_t> input = getUserNumber(httpRequest.getURI());

    // GoldbachModel calculator;  // Start the calculator.

    // // Saves the response for every input before sending it back
    // for (int64_t i = 0; i < (int64_t) input.size(); i++) {
    //   // Saves a vector with the result of the current input:
    //   std::vector<int64_t> result = calculator.handleOperation(input[i]);

    //   std::string title = "Goldbach sums of " + std::to_string(input[i]);

    //   std::string number = std::to_string(input[i]);

    //   httpResponse.body()
    //   << "<!DOCTYPE html>\n"  // Operator "<<" overloaded.
    //   << "<html lang=\"en\">\n"
    //   << "  <meta charset=\"ascii\"/>\n"
    //   << "  <title>" << title << "</title>\n"
    //   << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
    //   << "  <h1>" << title << "</h1>\n";

    //   if ((input[i] <= 5 && input[i] % 2) || (input[i] <= 2)) {
    //     // In case of a number smaller than 2:
    //     httpResponse.body() << "  <h2 class=\"err\">" << number << "</h2>\n"
    //                         << "  <p>" << number
    //                         << ": invalid number, must "
    //                           "be greater than 2 if even "
    //                           "and 5 if odd</p>\n";

    //   } else if (input[i] % 2 && !result.empty()) {
    //     // If the number is odd:
    //     sumCount = result.back();
    //     result.pop_back();
    //     httpResponse.body() << "  <h2>" << number << "</h2>\n"
    //                         << "  <p>" << number << " = <br>\n";
    //     for (int64_t i = 0; i < sumCount * 3; i += 3) {
    //       a = result[i];
    //       b = result[i + 1];
    //       c = result[i + 2];

    //       httpResponse.body() << a << " + " << b << " + " << c << "<br>\n";
    //     }

    //     httpResponse.body() << "</p>\n";

    //   } else if (!(input[i] % 2) && !result.empty()) {
    //     // If the number is even:
    //     sumCount = result.back();
    //     result.pop_back();
    //     httpResponse.body() << "  <h2>" << number << "</h2>\n"
    //                         << "  <p>" << number << " = <br>\n";

    //     for (int64_t i = 0; i < sumCount * 2; i += 2) {
    //       a = result[i];
    //       b = result[i + 1];

    //       httpResponse.body() << a << " + " << b << "<br>\n";
    //     }

    //     httpResponse.body() << "</p>\n";
    //   }
    // }

    // httpResponse.body() << "  <hr><p><a href=\"/goldbach\">Back</a></p>\n"
    //                       << "</html>\n";

    // return httpResponse.send();
  } catch (const std::exception& e) {
    // In case of error:
    std::string title = "Invalid request";
    httpResponse.body() << "<!DOCTYPE html>\n"
                        << "<html lang=\"en\">\n"
                        << "  <meta charset=\"ascii\"/>\n"
                        << "  <title>" << title << "</title>\n"
                        << "  <style>body {font-family: monospace} .err "
                           "{color: red}</style>\n"
                        << "  <h1 class=\"err\">" << title << "</h1>\n"
                        << "  <p>Invalid request for goldbach</p>\n"
                        << "  <hr><p><a href=\"/goldbach\">Back</a></p>\n"
                        << "</html>\n";

    //  return httpResponse.send();
  }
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
