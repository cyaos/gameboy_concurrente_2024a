// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#include <algorithm>
#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>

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

  // If the request starts with "fact/" is for this web app:
  if (httpRequest.getURI().rfind("/fact/fact", 0) == 0) {
    //succesGettingNumber = true;
    return true;
  }

  // Unrecognized request:
  return false;
}

// TODO(you): Fix code redundancy in the following methods:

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

    // TODO(you) el input hay que cambiarlo por uno de tipo texto, ya que de
    // número sólo permite un único input, mientras que texto más inputs.
    << "    <input type=\"text\" name=\"number\" required/>\n"
    << "    <button type=\"submit\">Factorize</button>\n"
    << "  </form>\n"
    << "</html>\n";

  // Send the response to the client (user agent):
  return httpResponse.send();
}

bool FactWebApp::getUserNumber(HttpRequest& httpRequest
  , HttpResponse& httpResponse, std::vector<int64_t>* num){
  (void)httpResponse;
    succesGettingNumber = false;

    std::string uri = httpRequest.getURI();
    std::vector<int64_t> temp;
    // Expresión regular para buscar números en el texto de la URI.
    std::regex numberRegex("-?\\d+(?:\\.\\d+)?");

    // Busca todas las coincidencias de la expresión regular en la URI.
    std::sregex_iterator it(uri.begin(), uri.end(), numberRegex);
    std::sregex_iterator end;

    // Itera sobre las coincidencias y guarda los números en el vector.
    for (; it != end; ++it) {
        std::string matchStr = it->str();
        int64_t number = std::stoll(matchStr);
        //Log::append(Log::INFO, "numbers readed", std::to_string(number));
        temp.push_back(number);
    }

    // Si se encontraron números, establece el indicador de éxito y devuelve true.
    *num = temp;
    if (!temp.empty()) {
        succesGettingNumber = true;
        return true;
    }
    // Si no se encontraron números, devuelve false.
    return false;
}

bool FactWebApp::showResult(HttpRequest& httpRequest, HttpResponse& httpResponse, 
int64_t number, std::vector<int64_t> result) {
  return this->serveFactorization(httpRequest, httpResponse, number, result);
}

bool FactWebApp::serveFactorization(HttpRequest& httpRequest
  , HttpResponse& httpResponse, int64_t number, std::vector<int64_t> result) {
  (void)httpRequest;
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");
  // Set HTTP response metadata (headers):
  // httpResponse.setHeader("Server", "AttoServer v1.0");
  // httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // // If a number was asked in the form "/fact/1223"
  // // or "/fact?number=1223"
  // // TODO(you): URI can be a multi-value list, e.g: 100,2784,-53,200771728
  // // TODO(you): Use arbitrary precision for numbers larger than int64_t.
  // // TODO(you): Modularize this method.
  // std::smatch matches;
  // std::regex inQuery("^/fact/fact(/|\\?number=)(\\d+)$");
  // // Ésta expresión regular es complicada, se puede hacer una combinación de
  // // manejo de strings y de expresiones regulares.
  // // Lo bueno de las expresiones regulares es que identifican fácilmente
  // // solicitudes maliciosas a diferencia del manejo de strings que no.
  // // Hacer solo manejo de strings es complicado ya que se deben manejar muchos
  // // casos distintos.
  if (succesGettingNumber) {
  //   assert(matches.length() >= 3);
  //   const int64_t number = std::stoll(matches[2]);

    // TODO(you): Factorization must not be done by factorization threads.
    // Build the body of the response.

    // Todo lo necesario para crear el HTML ya esta incluido aquí.
    //FactModel fact = FactModel(number);
    std::string title = "Prime factorization of " + std::to_string(number);
    httpResponse.body() << "<!DOCTYPE html>\n"  // Operator "<<" overloaded.
      << "<html lang=\"en\">\n"
      << "  <meta charset=\"ascii\"/>\n"
      << "  <title>" << title << "</title>\n"
      << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
      << "  <h1>" << title << "</h1>\n";
      if(number > 1 && result.empty()){
        httpResponse.body() << "  <h2>" << number << "</h2>\n"
      << "  <p>" << number << " is prime</p>\n";
      }else if(number > 1 && !result.empty()){
        httpResponse.body() << "  <h2>" << number << "</h2>\n"
        << "  <p>" << number << " = ";
        for(int64_t i = 0; i < (int64_t)result.size(); i+=2){
          httpResponse.body() << result[i]
          << "<sup>" << result[i+1] << " </sup>";
        }
        httpResponse.body() << "</p>\n";
      }else if(number == 1){
        httpResponse.body() << "  <h2>1</h2>\n"
        << "  <p>1 it's not prime neither composite\n" 
        << "  its only factor its itselft</p>\n";
      }else if (number <= 0){
        httpResponse.body()
        << "  <h2 class=\"err\">" << number << "</h2>\n"
        << "  <p>" << number << ": invalid number</p>\n";
      }
      httpResponse.body() 
      << "  <hr><p><a href=\"/fact\">Back</a></p>\n"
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
      << "  <p>Invalid request for factorization</p>\n"
      << "  <hr><p><a href=\"/fact\">Back</a></p>\n"
      << "</html>\n";
  }

  // Send the response to the client (user agent):
  return true;
}
