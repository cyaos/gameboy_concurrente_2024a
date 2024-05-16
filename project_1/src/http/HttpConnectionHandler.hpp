// Copyright 2024 GameBoy

#ifndef HTTPCONNECTIONHANDLER_H
#define HTTPCONNECTIONHANDLER_H

#include <vector>

#include "common.hpp"
#include "Socket.hpp"
#include "HttpResponse.hpp"
#include "HttpRequest.hpp"
#include "HttpApp.hpp"


/**
 * @brief HTTPconnection handles connections from a queue.
*/
class HttpConnectionHandler{
 protected:
  /// Vector of applications to be used in the webserver.
  /// copied from HTTPserver.
  std::vector<HttpApp*> applications;

 private:
  /**
   * @brief Handles a request made by a client.
   * 
   * @param httpRequest the request.
   * @param httpResponse the response to make.
   * @return bool true if handled, false otherwise.
   */
  virtual bool handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse);

  /**
   * @brief Route that provide an answer according to the URI value.
   * @details Example: how numbers and homepage are not handled the same way.
   * @param httpRequest the request that will be routed.
   * @param httpResponse the response made by the application.
  */
  bool route(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /**
   * @brief Shows a 'non found' resource in the server.
   * @details It is called when a request is not handled.
   * @param httpRequest request to be handled.
   * @param httpResponse response to be made.
   * @return bool true if the request was handled, false otherwise.
  */
  bool serveNotFound(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /**
   * @brief Sets the list of applications used on the web server.
   * @param applications Applications that will be used to handle requests.
  */
  void setApplicationsVector(std::vector<HttpApp*> &applications);

 public:
  /**
   * @brief Constructor.
   * @details Creates a new HttpHandler object.
  */
  HttpConnectionHandler();

  /**
   * @brief Destructor.
   * @details Destroys the HttpHandler object.
  */
  ~HttpConnectionHandler();
  void setWebApps(const std::vector<HttpApp*>& applications);
  /**
   * @brief Method called each time a client connection request is accepted.
   * @param client a socket to be consumed.
  */
  void handleClientConnection(Socket& client);
  bool HttpConnectionHandler::handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse);
};

#endif  // HTTPCONNECTIONHANDLER_H
