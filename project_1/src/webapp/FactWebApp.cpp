// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

#include "FactWebApp.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"

FactWebApp::FactWebApp() {
}

FactWebApp::~FactWebApp() {
}

void FactWebApp::start() {
  // TODO(you): Start producers, consumers, assemblers...
}

void FactWebApp::stop() {
  // TODO(you): Stop producers, consumers, assemblers...
}

bool FactWebApp::handleHttpRequest(HttpRequest& httpRequest,
  HttpResponse& httpResponse) {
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

bool FactWebApp::serveHomepage(HttpRequest& httpRequest
  , HttpResponse& httpResponse) {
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

bool FactWebApp::getUserNumber(HttpRequest& httpRequest
  , HttpResponse& httpResponse, std::vector<int64_t>* num) {
  (void)httpResponse;
  succesGettingNumber = false;

  std::string uri = httpRequest.getURI();
  std::vector<int64_t> temp;
  // regex for searching numbers in the URI
  std::regex numberRegex("-?\\d+(?:\\.\\d+)?");
  // searches all the matches
  std::sregex_iterator it(uri.begin(), uri.end(), numberRegex);
  std::sregex_iterator end;

  // goes over all the matches and store them in a vector
  for (; it != end; ++it) {
    std::string matchStr = it->str();
    int64_t number = std::stoll(matchStr);
    temp.push_back(number);
  }

  // store this vector temp in the direction of the *vector recived
  *num = temp;
  if (!temp.empty()) {
    // if not empty, there was succes
    succesGettingNumber = true;
    return true;
  }
    // if empty
  return false;
}

bool FactWebApp::showResult(HttpRequest& httpRequest,
HttpResponse& httpResponse, int64_t number, std::vector<int64_t> result) {
  // calls the function that shows the result of a factorization
  return this->serveFactorization(httpRequest, httpResponse, number, result);
}

bool FactWebApp::serveFactorization(HttpRequest& httpRequest
  , HttpResponse& httpResponse, int64_t number, std::vector<int64_t> result) {
  (void)httpRequest;
  // set the headers
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");
  if (succesGettingNumber) {
    // if the numbers were previously readed succesfully
    std::string title = "Prime factorization of " + std::to_string(number);
    httpResponse.body() << "<!DOCTYPE html>\n"  // Operator "<<" overloaded.
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
      << "  <h1>" << title << "</h1>\n";
      if (number > 1 && result.empty()) {
        // in case of a prime number
        httpResponse.body() << "  <h2>" << number << "</h2>\n"
      << "  <p>" << number << " is prime</p>\n";
      } else if (number > 1 && !result.empty()) {
        // in case of a composite number with a prime factorization
        httpResponse.body() << "  <h2>" << number << "</h2>\n"
        << "  <p>" << number << " = ";
        for (int64_t i = 0; i < (int64_t)result.size(); i+=2) {
          httpResponse.body() << result[i]
          << "<sup>" << result[i+1] << " </sup>";
        }
        httpResponse.body() << "</p>\n";
      } else if (number == 1) {
        // if the number is 1, wich is not prime neither composite
        httpResponse.body() << "  <h2>1</h2>\n"
        << "  <p>1 it's not prime neither composite\n"
        << "  its only factor its itselft</p>\n";
      } else if (number <= 0) {
        // if the number is 0 or a negative number
        httpResponse.body()
        << "  <h2 class=\"err\">" << number << "</h2>\n"
        << "  <p>" << number << ": invalid number</p>\n";
      }
      httpResponse.body()
      << "  <hr><p><a href=\"/fact\">Back</a></p>\n"
      << "</html>\n";
  } else {
    // in case of error
    std::string title = "Invalid request";
    httpResponse.body() << "<!DOCTYPE html>\n"
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
      << "  <h1 class=\"err\">" << title << "</h1>\n"
      << "  <p>Invalid request for factorization</p>\n"
      << "  <hr><p><a href=\"/fact\">Back</a></p>\n"
      << "</html>\n";
  }

  return true;
}
