// Copyright 2024 GameBoy

#include <string>

#include "HttpApp.hpp"
#include "HttpConnectionHandler.hpp"
#include "Log.hpp"
#include "NetworkAddress.hpp"
#include "Sender.hpp"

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
    HttpPackage_t package;

    // Create an object that parses the HttpRequest from the received socket:
    HttpRequest httpRequest(socket);
    HttpResponse httpResponse(socket);
    // If the request is not valid or an error happened:
    if (httpRequest.parse() == false) {
      Log::append(Log::ERROR, "request", "Invalid HTTP request received");

      // Non-valid requests are normal after a previous valid request. Do not
      // close the connection yet, because the valid request may take time to
      // be processed. Just stop waiting for more requests.
      break;  // Exit consume loop.
    } else {
      package.httpRequest = httpRequest;
      package.httpResponse = httpResponse;
      package.socket = socket;
      mutex.lock();
      package.id = *ID;
      (*ID)++;
      mutex.unlock();

      // Give subclass a chance to respond the HTTP request:
      // Returns a boolean indicating if the sent request was handled or not:
      const bool handled = this -> handleHttpRequest(package);

      // If subclass did not handle the request or the client used HTTP/1.0:
      if (!handled || httpRequest.getHttpVersion() == "HTTP/1.0") {
        Log::append(Log::ERROR, "request", "");

        // The socket will not be used anymore, so close the connection:
        socket.close();
        break;
      } else if (package.httpRequest.getURI().rfind("/fact/fact", 0) == 0) {
        package.isFact = true;
        this->sender->addPackage(package);
        this->produce(package);
      } else if (package.httpRequest.getURI().rfind("/goldbach/goldbach", 0)
        == 0) {
        package.isFact = false;
        this->sender->addPackage(package);
        this->produce(package);
      }
    }
    // This version handles just one client request per connection.
  }
}

/*// 1.2 Version:
void HttpConnectionHandler::consume(Socket socket) {
  HttpPackage_t httpPackage(socket);

  // While a specific client asks for HttpRequests in the same connection:
  while (true) {
    // If the request is not valid or an error happened:
    if (httpPackage.httpRequest.parse() == false) {
      Log::append(Log::ERROR, "request", "Invalid HTTP request received");

      // Non-valid requests are normal after a previous valid request. Do not
      // close the connection yet, because the valid request may take time to
      // be processed. Just stop waiting for more requests.
      break;  // Exit consume loop.
    }

    // If a complete and valid HttpRequest was received:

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
      // Produce a HttpPackage that encapsulates the HttpRequest and Response
      // obtained from the socket:
      std::cout << "Hola 1\n";
      this -> produce(httpPackage);  // BUG
      std::cout << "Hola 2\n";
    }
  }
}*/

bool HttpConnectionHandler::route(HttpPackage_t package) {
  bool dispatch = true;  // TEST

  // Traverse the chain of applications:
  for (size_t index = 0; index < this -> applications.size(); ++index) {
    // If this application handles the request:
    HttpApp* app = this -> applications[index];

    if (app -> handleHttpRequest(package.httpRequest, package.httpResponse,
     dispatch)) {
      /*
      if(dispatch){
        this->httpDispatcher->getConsumingQueue()->enqueue(package);
        //llamar al sender y recibir un true
      }*/
      return true;
    }
  }
  // Unrecognized request:
  return this -> serveNotFound(package.httpRequest, package.httpResponse);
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

bool HttpConnectionHandler::handleHttpRequest(HttpPackage_t package) {
  // Print the IP and port from client:
  const NetworkAddress& address = package.httpRequest.getNetworkAddress();

  Log::append(Log::INFO, "connection",
    std::string("connection established with client ") + address.getIP()
    + " port " + std::to_string(address.getPort()));

  // Print HTTP request:
  Log::append(Log::INFO, "request", package.httpRequest.getMethod()
    + ' ' + package.httpRequest.getURI()
    + ' ' + package.httpRequest.getHttpVersion());

  return this -> route(package);
}

void HttpConnectionHandler::setDispatcher(HttpDispatcher* dispatcher) {
  this->httpDispatcher = dispatcher;
}

HttpDispatcher* HttpConnectionHandler::getDispatcher() {
  return this->httpDispatcher;
}

void HttpConnectionHandler::setID(int64_t * num) {
  this->ID = num;
}

int64_t * HttpConnectionHandler::getID() {
  return this->ID;
}

void HttpConnectionHandler::setSender(Sender * sender) {
  this->sender = sender;
}
