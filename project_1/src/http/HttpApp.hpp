// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#ifndef HTTPAPP_H
#define HTTPAPP_H

#include <iostream>
#include <vector>

#include "common.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"

#include "Queue.hpp"
#include "Structs.hpp"

class HttpRequest;   // Forward declaration.
class HttpResponse;  // Forward declaration.

/// @brief Base class for all web applications that can be registered with the
/// web server.
class HttpApp {
  /// Web application objects are usually complex. This base class does not
  /// require child classes to allow copying.
  DISABLE_COPY(HttpApp);

 protected:
  bool succesGettingNumber;

 public:
  //  std::string key;
  //  Queue<reqResp_t>* entrance;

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

  /// @brief read the number(s) inserted by the user and store them in a
  /// vector.
  /// @param httpRequest server request.
  /// @param httpResponse server response.
  /// @param num vector in wich the numbers are stored.
  /// @return true if succes, false otherwhise.
  virtual bool getUserNumber(HttpRequest& httpRequest,
                             HttpResponse& httpResponse,
                             std::vector<int64_t>* num) = 0;

  /// @brief shows to the user, in the interface, the result of the operation
  /// based on the received vector that carries the results
  /// @param httpRequest server request
  /// @param httpResponse server response
  /// @param number number in wich the operation was made
  /// @param result vector that contains the result
  /// @return true by default
  virtual bool showResult(HttpRequest& httpRequest, HttpResponse& httpResponse,
                          int64_t number, std::vector<int64_t> result) = 0;

  /// Called when the web server stops, in order to allow the web application
  /// clean up resoruces and finish as well.
  virtual void stop();

  /// @brief Shows the main homepage where the user is able to choose between
  /// the applications to use
  /// @param httpRequest server request
  /// @param httpResponse server response
  /// @return true if the application handled the response
  /// false if else
  bool overallHomePage(HttpRequest& httpRequest, HttpResponse& httpResponse);
};

#endif  // HTTPAPP_H
