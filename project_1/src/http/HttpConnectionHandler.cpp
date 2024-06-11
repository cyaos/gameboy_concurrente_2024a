// Copyright 2024 GameBoy

#include <string>

#include "HttpApp.hpp"
#include "HttpConnectionHandler.hpp"
#include "Log.hpp"
#include "Model.hpp"
#include "NetworkAddress.hpp"

void HttpConnectionHandler::setAppsQueue(std::vector<HttpApp*> applications) {
  this -> applications = applications;
}

void HttpConnectionHandler::setModels(std::vector<Model*> models) {
  this -> models = models;
}

int HttpConnectionHandler::run() {
  this -> consumeForever();
  return 0;
}

void HttpConnectionHandler::consume(Socket client) {
  // While a specific client asks for HttpRequests in the same connection:
  while (true) {
    // Create an object that parses the HTTP request from the socket:
    HttpRequest httpRequest(client);

    // If the request is not valid or an error happened:
    if (!httpRequest.parse()) {
      Log::append(Log::ERROR, "request", "Invalid HTTP request received");
      // Non-valid requests are normal after a previous valid request. Do not
      // close the connection yet, because the valid request may take time to
      // be processed. Just stop waiting for more requests.
      break;
    }

    // A complete HTTP client request was received. Create an object for the
    // server responds to that client's request.
    HttpResponse httpResponse(client);
    // Give subclass a chance to respond the HTTP request:
    // Pasa los parámetros por copia, no por referencia.
    // Retorna un booleano indicando si se pudo o no manejar el request enviado.
    const bool handled = this -> handleHttpRequest(httpRequest, httpResponse);
    std::cout << handled;
    // If subclass did not handle the request or the client used HTTP/1.0:
    if (!handled || httpRequest.getHttpVersion() == "HTTP/1.0") {
      Log::append(Log::ERROR, "request", "");
      // The socket will not be used anymore, so close the connection:
      client.close();
      break;
    }

    // This version handles just one client request per connection.
  }
}

bool HttpConnectionHandler::route(HttpRequest& httpRequest,
  HttpResponse& httpResponse) {
  // Traverse the chain of applications:
  for (size_t index = 0; index < applications.size(); ++index) {
    HttpApp* currentApp = (applications)[index];
    Model* currentModel = (models)[index];
    // Pointer to the vector in wich the numbers inserted by the user are going
    // to be stored
    std::vector<int64_t>* num = &this -> number;
    if (currentApp->handleHttpRequest(httpRequest, httpResponse)) {
      // If this application handles the request:
      bool readed = currentApp -> getUserNumber(httpRequest, httpResponse, num);
      if (readed) {
        // if the numbers were stored successfully:
        for (int64_t i = 0; i < (int64_t) this -> number.size(); i++) {
          // Applying the operation to every number stored
          std::vector<int64_t> result =
          currentModel -> handleOperation(this -> number[i]);

          // Prepares the output with the result:
          currentApp-> showResult(httpRequest, httpResponse, number[i], result);
        }

        // Shows the result to the user, by the interface:
        return httpResponse.send();
      }
    }
  }

  // Unrecognized request:
  return this -> serveNotFound(httpRequest, httpResponse);  // false.
}

bool HttpConnectionHandler::serveNotFound(HttpRequest& httpRequest,
    HttpResponse& httpResponse) {

  (void) httpRequest;

  // Set HTTP response metadata (headers):
  httpResponse.setStatusCode(404);
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // Build the body of the response:
  std::string title = "Not found";
  httpResponse.body() << "<!DOCTYPE html>\n"
    << "<html lang=\"en\">\n"
    << "  <meta charset=\"ascii\"/>\n"
    << "  <title>" << title << "</title>\n"
    << "  <style>body {font-family: monospace} h1 {color: red}</style>\n"
    << "  <h1>" << title << "</h1>\n"
    << "  <p>The requested resouce was not found on this server.</p>\n"
    << "  <hr><p><a href=\"/fact\">Homepage</a></p>\n"
    << "</html>\n";

  // Send the response to the client (user agent):
  return httpResponse.send();
}

bool HttpConnectionHandler::handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) {
  // Print the IP and port from client:
  const NetworkAddress& address = httpRequest.getNetworkAddress();
  Log::append(Log::INFO, "connection",
    std::string("connection established with client ") + address.getIP()
    + " port " + std::to_string(address.getPort()));

  // Print HTTP request:
  Log::append(Log::INFO, "request", httpRequest.getMethod()
    + ' ' + httpRequest.getURI()
    + ' ' + httpRequest.getHttpVersion());

  return this -> route(httpRequest, httpResponse);
}
