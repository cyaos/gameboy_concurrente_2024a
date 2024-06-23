// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#include "FactWebApp.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

#include "Sender.hpp"
#include "Organizer.hpp"
#include "Structs.hpp"

FactWebApp::FactWebApp() {}

FactWebApp::~FactWebApp() {}

void FactWebApp::start(uint64_t totalSolvers) {
  // Start the production chain components:
  this -> totalSolvers = totalSolvers;

  this -> URIqueue = new Queue<HttpPackage_t>();
  this -> uriAnalyzer.setConsumingQueue(this -> URIqueue);

  this -> procecedURIQueue = new Queue<Element_t>();
  uriAnalyzer.setProducingQueue(this -> procecedURIQueue);

  this -> uriAnalyzer.startThread();
  // std::cout << "Started uri thread" << std::endl;

  // Queue<Element_t>* solvedQueue = new Queue<Element_t>();

  this -> models = std::vector<FactModel*>();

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
    FactModel* newModelPtr = new FactModel();
    newModelPtr -> setConsumingQueue(this -> procecedURIQueue);
    newModelPtr -> setProducingQueue(this -> solvedQueue);
    models.push_back(newModelPtr);

    //  this -> models[i] -> startThread();  // NEW
    //  std::cout << "Started model thread" << std::endl;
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

void FactWebApp::stop() {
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

/*bool FactWebApp::handleHttpRequest(HttpRequest& httpRequest,
                                   HttpResponse& httpResponse, bool dispatch) {
  // If the home page was asked:
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/fact") {
    bool temp = false;
    dispatch = &temp;
    return this->serveHomepage(httpRequest, httpResponse);
  }

  // If the request starts with "/" it shows the main home page
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/") {
    bool temp = false;
    dispatch = &temp;
    return this->overallHomePage(httpRequest, httpResponse);
  }

  // If the request starts with "fact/" is for this web app:
  if (httpRequest.getURI().rfind("/fact/fact", 0) == 0) {
    bool temp = true;
    dispatch = &temp;
    return true;
  }

  // Unrecognized request:
  return false;
}*/

bool FactWebApp::handleHttpRequest(HttpRequest& httpRequest,
                                   HttpResponse& httpResponse, bool dispatch) {
  (void) dispatch;

  // If the home page was asked:
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/fact") {
    return this -> serveHomepage(httpRequest, httpResponse);
  }

  // If the request starts with "/" it shows the main home page
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/") {
    return this -> overallHomePage(httpRequest, httpResponse);
  }

  // If the request starts with "fact/" is for this web app:
  if (httpRequest.getURI().rfind("/fact/fact", 0) == 0) {
    return true;
  }

  // Unrecognized request:
  return false;
}

int FactWebApp::run() {
  this -> consumeForever();
  return EXIT_SUCCESS;
}

void FactWebApp::consume(HttpPackage_t package) {
  // std::vector<int64_t> inputs =
  // getUserNumber(httpPackage.httpRequest.getURI());
  // TODO(any): implement the rest.

  // mandarle el package al sender
  uriAnalyzer.getConsumingQueue() -> enqueue(package);
}

bool FactWebApp::serveHomepage(HttpRequest& httpRequest,
                               HttpResponse& httpResponse) {
  (void) httpRequest;

  // Set HTTP response metadata (headers):
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // Build the body of the response:
  std::string title = "Prime factorization";

  httpResponse.body() << "<!DOCTYPE html>\n"
                      << "<html lang=\"en\">\n"
                      << "  <meta charset=\"ascii\"/>\n"
                      << "  <title>" << title << "</title>\n"
                      << "  <style>body {font-family: monospace}</style>\n"
                      << "  <h1>" << title << "</h1>\n"
                      << "  <form method=\"get\" action=\"/fact/fact\">\n"
                      << "    <label for=\"number\">Number</label>\n"
                      << "    <input type=\"text\" name=\"number\" required/>\n"
                      << "    <button type=\"submit\">Factorize</button>\n"
                      << "  </form>\n\n"
                      << "  <p><a href=\"/\">Homepage</a></p>\n"
                      << "</html>\n";

  // Send the response to the client (user agent):
  return httpResponse.send();
}

std::vector<int64_t> FactWebApp::getUserNumber(const std::string& URI) {
  std::string uri = URI;

  std::vector<int64_t> numberVec;

  // Regex for searching numbers in the URI:
  std::regex numberRegex("-?\\d+(?:\\.\\d+)?");

  // Searches for all the matches:
  std::sregex_iterator it(uri.begin(), uri.end(), numberRegex);
  std::sregex_iterator end;

  // Goes over all the matches and store them in a vector:
  for (; it != end; ++it) {
    std::string matchStr = it -> str();
    int64_t number = std::stoll(matchStr);
    numberVec.push_back(number);
  }

  return numberVec;
}

bool FactWebApp::serveFactorization(HttpRequest& httpRequest,
                                    HttpResponse& httpResponse) {
  (void)httpRequest;

  // Set the headers:
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  try {
    // Gets the vector of inputs by the user:
    std::vector<int64_t> input = getUserNumber(httpRequest.getURI());

    // Starts the calculator:
    // FactModel calculator;

    // For each one of the inputs it saves the message to be sent to the user
    // with the responses:
    // for (int64_t i = 0; i < (int64_t) input.size(); i++) {
    //   // Saves the vector of results after the calculator handles the
    //   request: std::vector<int64_t> result =
    //   calculator.handleOperation(input[i]); std::string title = "Prime
    //   factorization of " + std::to_string(input[i]); std::string number =
    //   std::to_string(input[i]);

    //   httpResponse.body() << "<!DOCTYPE html>\n"  // Operator "<<"
    //   overloaded.
    //   << "<html lang=\"en\">\n"
    //   << "  <meta charset=\"ascii\"/>\n"
    //   << "  <title>" << title << "</title>\n"
    //   << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
    //   << "  <h1>" << title << "</h1>\n";

    //   if (input[i] > 1 && result.empty()) {
    //     // In case of a prime number:
    //     httpResponse.body() << "  <h2>" << number << "</h2>\n"
    //   << "  <p>" << number << " is prime</p>\n";

    //   } else if (input[i] > 1 && !result.empty()) {
    //     // In case of a composite number with a prime factorization:
    //     httpResponse.body() << "  <h2>" << number << "</h2>\n"
    //     << "  <p>" << number << " = ";
    //     for (int64_t j = 0; j < (int64_t)result.size(); j+=2) {
    //       httpResponse.body() << result[j]
    //       << "<sup>" << result[j+1] << " </sup>";
    //     }

    //     httpResponse.body() << "</p>\n";

    //   } else if (input[i] == 1) {
    //     // If the number is 1, wich is not prime neither composite:
    //     httpResponse.body() << "  <h2>1</h2>\n"
    //     << "  <p>1 it's not prime neither composite\n"
    //     << "  its only factor its itselft</p>\n";

    //   } else if (input[i] <= 0) {
    //     // If the number is 0 or a negative number:
    //     httpResponse.body()
    //     << "  <h2 class=\"err\">" << number << "</h2>\n"
    //     << "  <p>" << number << ": invalid number</p>\n";
    //   }
    // }

    // httpResponse.body()
    //   << "  <hr><p><a href=\"/fact\">Back</a></p>\n"
    //   << "</html>\n";

    // return httpResponse.send();
  } catch (const std::exception& e) {
    // In case of error:
    std::string title = "Invalid request";
    httpResponse.body()
        << "<!DOCTYPE html>\n"
        << "<html lang=\"en\">\n"
        << "  <meta charset=\"ascii\"/>\n"
        << "  <title>" << title << "</title>\n"
        << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
        << "  <h1 class=\"err\">" << title << "</h1>\n"
        << "  <p>Invalid request for factorization</p>\n"
        << "  <hr><p><a href=\"/fact\">Back</a></p>\n"
        << "</html>\n";

    // return httpResponse.send();
  }

  return httpResponse.send();
}
