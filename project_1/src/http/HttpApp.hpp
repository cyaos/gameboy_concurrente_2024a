// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#ifndef HTTPAPP_H
#define HTTPAPP_H

#include <iostream>
#include <vector>
#include <string>

#include "common.hpp"
#include "Consumer.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "Model.hpp"
#include "Queue.hpp"
#include "URIAnalyzer.hpp"
#include "Structs.hpp"
#include "Sender.hpp"

class HttpRequest;   // Forward declaration.
class HttpResponse;  // Forward declaration.

/// @brief Base class for all web applications that can be registered with the
/// web server.

class HttpApp : public Consumer <HttpPackage_t> {
  /// Web application objects are usually complex. This base class does not
  /// require child classes to allow copying.
  DISABLE_COPY(HttpApp);

 protected:
  bool succesGettingNumber;

 public:
  /// Unique identifier for each WebApp.
  std::string appKey;

  /// ...
  uint64_t totalSolvers;

  /// ...
  URIAnalyzer uriAnalyzer;
  Queue<Element_t> * solved;
  Sender * sender;
  /// ...
  //  std::vector<Model*>* models;  // Solvers.
  //  std::vector<T*>* models;  // Solvers.

  // Entry queue of HttpPackages.
  // Queue<HttpPackage>* entryQueue;

  /// Constructor:
  // HttpApp() = default;
  HttpApp();

  /// Destructor:
  ~HttpApp() = default;

  /// @brief Method called by the web server when it is started.
  virtual void start(uint64_t totalSolvers);

  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true if this application handled the request, false otherwise
  /// and another chained application should handle it.
  virtual bool handleHttpRequest(HttpRequest& httpRequest,
                                HttpResponse& httpResponse, bool dispatch) = 0;

  /// @brief read the number(s) inserted by the user and store them in a vector
  /// @param httpRequest server request.
  /// @param httpResponse server response.
  /// @return the vector of numbers.
  virtual std::vector<int64_t> getUserNumber(const std::string& URI) = 0;

  /// Called when the web server stops, in order to allow the web application
  /// clean up resoruces and finish as well.
  virtual void stop();

  /// @brief Shows the main homepage where the user is able to choose between
  /// the applications to use.
  /// @param httpRequest server request.
  /// @param httpResponse server response.
  /// @return true if the application handled the response, false if else.
  bool overallHomePage(HttpRequest& httpRequest, HttpResponse& httpResponse);

  void setAppKey(std::string appKey);

  std::string getAppKey() const;
  void setSolvedQueue(Queue<Element_t> * solvedQueue);
  void setSender(Sender * sender);
};

#endif  // HTTPAPP_H
