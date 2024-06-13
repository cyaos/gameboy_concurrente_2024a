// Copyright 2024 GameBoy

#include <string>

#include "HttpApp.hpp"
#include "HttpConnectionHandler.hpp"
#include "Log.hpp"
#include "NetworkAddress.hpp"

void HttpConnectionHandler::setAppsQueue(std::vector<HttpApp*> applications) {
  this -> applications = applications;
}

int HttpConnectionHandler::run() {
  this -> consumeForever();
  return 0;
}

//  1.1 Version:
void HttpConnectionHandler::consume(Socket socket) {
  // While a specific client asks for HttpRequests in the same connection:
  while (true) {
    // Create an object that parses the HttpRequest from the received socket:
    HttpRequest httpRequest(socket);

    HttpPackage_t httpPackage(socket);

    // If the request is not valid or an error happened:
    if (httpRequest.parse() == false) {
      Log::append(Log::ERROR, "request", "Invalid HTTP request received");

      // Non-valid requests are normal after a previous valid request. Do not
      // close the connection yet, because the valid request may take time to
      // be processed. Just stop waiting for more requests.
      break;  // Exit consume loop.
    }

    // If a complete and valid HttpRequest was received:

    // Create an HttpResponse object to respond to the client's request:
    HttpResponse httpResponse(socket);

    // Give subclass a chance to respond the HTTP request:
    // Returns a boolean indicating if the sent request was handled or not:
    const bool handled = this -> handleHttpRequest(httpRequest, httpResponse);

    // If subclass did not handle the request or the client used HTTP/1.0:
    if (!handled || httpRequest.getHttpVersion() == "HTTP/1.0") {
      Log::append(Log::ERROR, "request", "");

      // The socket will not be used anymore, so close the connection:
      socket.close();
      break;
    }

    // This version handles just one client request per connection.
  }
}

/*
// 1.2 Version:
void HttpConnectionHandler::consume(Socket socket) {
  // While a specific client asks for HttpRequests in the same connection:
  while (true) {
    // Create an object that parses the HttpRequest from the received socket:
    HttpPackage_t httpPackage(socket);

    // If the request is not valid or an error happened:
    if (httpPackage.httpRequest.parse() == false) {
      Log::append(Log::ERROR, "request", "Invalid HTTP request received");

      // Non-valid requests are normal after a previous valid request. Do not
      // close the connection yet, because the valid request may take time to
      // be processed. Just stop waiting for more requests.
      break;  // Exit consume loop.
    }

    // If a complete and valid HttpRequest was received:

    // Create an HttpResponse object to respond to the client's request:
    HttpResponse httpResponse(socket);

    // Give subclass a chance to respond the HTTP request:
    // Returns a boolean indicating if the sent request was handled or not:
    const bool handled = this -> handleHttpRequest(httpPackage.httpRequest,
                                                    httpPackage.httpResponse);

    // If subclass did not handle the request or the client used HTTP/1.0:
    if (!handled || httpPackage.httpRequest.getHttpVersion() == "HTTP/1.0") {
      Log::append(Log::ERROR, "request", "");

      // The socket will not be used anymore, so close the connection:
      socket.close();
      break;

    } else {
      this -> produce(httpPackage);
    }
  }
}*/

bool HttpConnectionHandler::route(HttpRequest& httpRequest,
  HttpResponse& httpResponse) {
  // Traverse the chain of applications:
  for (size_t index = 0; index < this -> applications.size(); ++index) {
    // If this application handles the request:
    HttpApp* app = this -> applications[index];
    if (app -> handleHttpRequest(httpRequest, httpResponse)) {
      return true;
    }
  }

  // Unrecognized request:
  return this -> serveNotFound(httpRequest, httpResponse);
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
