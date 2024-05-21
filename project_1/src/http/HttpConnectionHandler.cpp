// Copyright 2024 GameBoy

#include <string>

#include "HttpConnectionHandler.hpp"
#include "Log.hpp"
#include "HttpApp.hpp"
#include "NetworkAddress.hpp"
#include "../model/Model.hpp"

HttpConnectionHandler::HttpConnectionHandler(
  std::vector<HttpApp*>* applications, std::vector<Model*>* models,
  Queue<Socket>* queue = nullptr):
  applications(applications)
  {
  this->models = models; 
  this->applications = applications;
  this->consumingQueue = queue;
}

HttpConnectionHandler::~HttpConnectionHandler() {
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

    // If subclass did not handle the request or the client used HTTP/1.0:
    if (!handled || httpRequest.getHttpVersion() == "HTTP/1.0") {
      // The socket will not be used anymore, so close the connection:
      client.close();
      break;
    }

    // This version handles just one client request per connection.
    // TODO(you): Remove this break after parallelizing this method.
    // Se elimina ya que la conexión debe seguir recibiendo requests de un mismo
    // socket.
    //break;
  }
}

bool HttpConnectionHandler::route(HttpRequest& httpRequest,
    HttpResponse& httpResponse) {
  // Traverse the chain of applications:
  for (size_t index = 0; index < applications->size(); ++index) {
    // If this application handles the request:
    HttpApp* currentApp = (*applications)[index];
    Model* currentModel = (*models)[index];
    std::vector<int64_t>* num = &this->number;
    //std::vector<int64_t> result;
    if (currentApp->handleHttpRequest(httpRequest, httpResponse)) {
      bool readed = currentApp->getUserNumber(httpRequest, httpResponse, num);
      //Log::append(Log::INFO, "numbers readed", std::to_string(this->number[0]) );
      // if(number.empty()){
      //   Log::append(Log::INFO, "numbers readed", "vacio" );
      // }else{
      //   Log::append(Log::INFO, "numbers readed", std::to_string(this->number[0]) );
      // }
      if (readed){
        for (int64_t i = 0; i < (int64_t)this->number.size(); i++){
          //Log::append(Log::INFO, "numbers readed", std::to_string(this->number[0]) );
          std::vector<int64_t> result = currentModel->handleHttpRequest(this->number[i]);
          currentApp->showResult(httpRequest, httpResponse, number[i], result);
        }
        return httpResponse.send();
      }
    }
  }

  // Unrecognized request:
  return this->serveNotFound(httpRequest, httpResponse);  // false.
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

// void HttpConnectionHandler::setNumber(int64_t n){
//   this->number = n;
// }

// int64_t HttpConnectionHandler::getNumber(){
//   return this->number;
// }