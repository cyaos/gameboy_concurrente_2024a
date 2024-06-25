// Copyright 2024 GameBoy

#include "Sender.hpp"

Sender::Sender():
  Consumer() {
  this->packageMap = new std::map<int64_t, HttpPackage_t>();
  }

Sender::~Sender() {
  if (this->packageMap) {
    packageMap->clear();
    delete packageMap;
  }
}

void Sender::consume(std::vector<Element_t> result) {
  // ID of the consumed vector, all the elements have the same ID
  int64_t actualID = result[0].id;
  // searches for the package that has the same ID 
  std::map<int64_t, HttpPackage_t>::iterator itr =
  this -> packageMap->find(actualID);
  HttpPackage_t matchingPackage = itr -> second;
  for (size_t i = 0; i < result.size(); i++) {
    // makes a response to the package for every element that is in the vector
    if (matchingPackage.isFact) { // if the request asks for a prime factorization
      buildHtmlFact(result[i], matchingPackage);
    } else { // if the request asks for a goldbach sum
      buildHtmlGold(result[i], matchingPackage);
    }
  }
  // sends the http response
  matchingPackage.httpResponse.send();
  // erase the package from the map
  this -> packageMap -> erase(matchingPackage.id);
}

int Sender::run() {
  this->consumeForever();

  return EXIT_SUCCESS;
}

void Sender::buildHtmlFact(Element_t element, HttpPackage_t package) {
  // Set the headers:
  HttpResponse& httpResponse = package.httpResponse;
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  try {
    std::string title =
        "Prime factorization of " + std::to_string(element.inputNumber);
    std::string number = std::to_string(element.inputNumber);

    httpResponse.body()
        << "<!DOCTYPE html>\n"  // Operator "<<" overloaded.
        << "<html lang=\"en\">\n"
        << "  <meta charset=\"ascii\"/>\n"
        << "  <title>" << title << "</title>\n"
        << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
        << "  <h1>" << title << "</h1>\n";

    if (element.inputNumber > 1 && element.result.empty()) {
      // In case of a prime number:
      httpResponse.body() << "  <h2>" << number << "</h2>\n"
                          << "  <p>" << number << " is prime</p>\n";

    } else if (element.inputNumber > 1 && !element.result.empty()) {
      // In case of a composite number with a prime factorization:
      httpResponse.body() << "  <h2>" << number << "</h2>\n"
                          << "  <p>" << number << " = ";
      for (int64_t j = 0; j < (int64_t)element.result.size(); j += 2) {
        httpResponse.body() << element.result[j] << "<sup>"
                            << element.result[j + 1] << " </sup>";
      }

      httpResponse.body() << "</p>\n";

    } else if (element.inputNumber == 1) {
      // If the number is 1, wich is not prime neither composite:
      httpResponse.body() << "  <h2>1</h2>\n"
                          << "  <p>1 it's not prime neither composite\n"
                          << "  its only factor its itselft</p>\n";

    } else if (element.inputNumber <= 0) {
      // If the number is 0 or a negative number:
      httpResponse.body() << "  <h2 class=\"err\">" << number << "</h2>\n"
                          << "  <p>" << number << ": invalid number</p>\n";
    }

    httpResponse.body() << "  <hr><p><a href=\"/fact\">Back</a></p>\n"
                        << "</html>\n";
    return;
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
                        << "  <p>Invalid request for factorization</p>\n"
                        << "  <hr><p><a href=\"/fact\">Back</a></p>\n"
                        << "</html>\n";
    return;
  }
}

void Sender::buildHtmlGold(Element_t element, HttpPackage_t package) {
  int64_t sumCount, a, b, c = 0;

  HttpResponse& httpResponse = package.httpResponse;

  // Set the headers:
  httpResponse.setHeader("Server", "AttoServer v1.1");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  try {
    std::vector<int64_t> result = element.result;

    std::string title =
        "Goldbach sums of " + std::to_string(element.inputNumber);

    std::string number = std::to_string(element.inputNumber);

    httpResponse.body()
        << "<!DOCTYPE html>\n"  // Operator "<<" overloaded.
        << "<html lang=\"en\">\n"
        << "  <meta charset=\"ascii\"/>\n"
        << "  <title>" << title << "</title>\n"
        << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
        << "  <h1>" << title << "</h1>\n";

    if ((element.inputNumber <= 5 && element.inputNumber % 2) ||
        (element.inputNumber <= 2)) {
      // In case of a number smaller than 2:
      httpResponse.body() << "  <h2 class=\"err\">" << number << "</h2>\n"
                          << "  <p>" << number
                          << ": invalid number, must "
                             "be greater than 2 if even "
                             "and 5 if odd</p>\n";

    } else if (element.inputNumber % 2 && !result.empty()) {
      // If the number is odd:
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

    } else if (!(element.inputNumber % 2) && !result.empty()) {
      // If the number is even:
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
    return;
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
    return;
  }
}

void Sender::addPackage(HttpPackage_t package) {
  // inserts a new package in the map
  this -> packageMap -> insert({package.id, package});
}
