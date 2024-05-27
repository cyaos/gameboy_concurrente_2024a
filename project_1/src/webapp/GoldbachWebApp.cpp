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
    return this->serveHomepage(httpRequest, httpResponse);
  }

  // If the request starts with "goldbach/" is for this web app:
  if (httpRequest.getURI().rfind("/goldbach/goldbach", 0) == 0) {
    return true;
  }

  // If the request starts with "/" it shows the main home page
  if (httpRequest.getMethod() == "GET" && httpRequest.getURI() == "/") {
    return this->overallHomePage(httpRequest, httpResponse);
  }

  // Unrecognized request:
  return false;
}

bool GoldbachWebApp::showResult(HttpRequest& httpRequest,
                                HttpResponse& httpResponse, int64_t number,
                                std::vector<int64_t> result) {
  // calls serveGoldbach to edit httpResponse
  return this->serveGoldbach(httpRequest, httpResponse, number, result);
}

// TODO(you): Fix code redundancy in the following methods:

bool GoldbachWebApp::serveHomepage(HttpRequest& httpRequest,
                                   HttpResponse& httpResponse) {
  (void)httpRequest;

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
                                   HttpResponse& httpResponse, int64_t number,
                                   std::vector<int64_t> result) {
  int64_t sumCount, a, b, c = 0;

  (void) httpRequest;

  // Set the headers:
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");
  if (succesGettingNumber) {
    // if the numbers were previously readed succesfully
    std::string title = "Goldbach sums of " + std::to_string(number);
    httpResponse.body()
        << "<!DOCTYPE html>\n"  // Operator "<<" overloaded.
        << "<html lang=\"en\">\n"
        << "  <meta charset=\"ascii\"/>\n"
        << "  <title>" << title << "</title>\n"
        << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
        << "  <h1>" << title << "</h1>\n";
    if ((number <= 5 && number % 2) || (number <= 2)) {
      // in case of a number smaller than 2
      httpResponse.body() << "  <h2 class=\"err\">" << number << "</h2>\n"
                          << "  <p>" << number
                          << ": invalid number, must be greater than 2 if even "
                             "and 5 if odd</p>\n";
    } else if (number % 2 && !result.empty()) {
      // if our number is odd
      sumCount = result.back();
      result.pop_back();
      httpResponse.body() << "  <h2>" << number << "</h2>\n"
                          << "  <p>" << number << " = <br>\n";
      for (int64_t i = 0; i < sumCount * 3; i += 3) {
        a = result[i];
        b = result[i + 1];
        c = result[i + 2];

        httpResponse.body() << a << " + " << b << " + " << c << "<br>\n";
      }

      httpResponse.body() << "</p>\n";
    } else if (!(number % 2) && !result.empty()) {
      // if our number is even
      sumCount = result.back();
      result.pop_back();
      httpResponse.body() << "  <h2>" << number << "</h2>\n"
                          << "  <p>" << number << " = <br>\n";
      for (int64_t i = 0; i < sumCount * 2; i += 2) {
        a = result[i];
        b = result[i + 1];

        httpResponse.body() << a << " + " << b << "<br>\n";
      }
      httpResponse.body() << "</p>\n";
    }
    httpResponse.body() << "  <hr><p><a href=\"/goldbach\">Back</a></p>\n"
                        << "</html>\n";

  } else {
    // in case of error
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
  }
  return true;
}

bool GoldbachWebApp::getUserNumber(HttpRequest& httpRequest,
                                   HttpResponse& httpResponse,
                                   std::vector<int64_t>* num) {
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
