// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#ifndef HTTPAPP_H
#define HTTPAPP_H

#include "common.hpp"
#include <iostream>
#include <vector>

class HttpRequest;   // Forward declaration.
class HttpResponse;  // Forward declaration.

/**
@brief Base class for all web applications that can be registered with the
web server.
*/
class HttpApp {
  /// Web application objects are usually complex. This base class does not
  /// require child classes to allow copying.
  DISABLE_COPY(HttpApp);

 protected:
  bool succesGettingNumber;
 public:
  /// Constructor:
  HttpApp() = default;

  /// Destructor:
  ~HttpApp() = default;

  /// Called by the web server when it is started.
  virtual void start();

  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true if this application handled the request, false otherwise
  /// and another chained application should handle it.
  virtual bool handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) = 0;
  virtual bool getUserNumber(HttpRequest& httpRequest, 
    HttpResponse& httpResponse, std::vector<int64_t>* num) = 0;
  virtual bool showResult(HttpRequest& httpRequest, HttpResponse& httpResponse,
  int64_t number, std::vector<int64_t> result) = 0;

  /// Called when the web server stops, in order to allow the web application
  /// clean up resoruces and finish as well.
  virtual void stop();
};

#endif  // HTTPAPP_H

