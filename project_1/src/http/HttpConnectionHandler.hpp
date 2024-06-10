// Copyright 2024 GameBoy

#ifndef HTTPCONNECTIONHANDLER_H
#define HTTPCONNECTIONHANDLER_H

#include <vector>

#include "common.hpp"
#include "Consumer.hpp"
#include "HttpApp.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Model.hpp"
#include "Socket.hpp"

/// @brief HTTPconnection handles connections from a queue.

//  class HttpConnectionHandler : public Assembler<Socket, requestResponse_t> {
class HttpConnectionHandler : public Consumer<Socket> {
 private:
  /// Chain of apps.
  std::vector<HttpApp*> applications;

  /// Chain of models.
  std::vector<Model*> models;

  /// Vector with the numbers inserted by the user.
  std::vector<int64_t> number;

  /**
   * @brief Calls consume forever to begin processing sockets in queue
   * @return error or success state of operation
   */
  int run() override;

  /**
   * @brief Handles a request made by a client.
   * @param httpRequest the request.
   * @param httpResponse the response to make.
   * @return bool true if handled, false otherwise.
   */
  bool handleHttpRequest(HttpRequest& httpRequest, HttpResponse& httpResponse);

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
   * @brief Process the given socket.
   * @param data socket to be processed.
   */
  void consume(Socket data) override;

 public:
  /**
   * @brief Constructor.
   * @details Creates a new HttpHandler object.
   * @param applications pointer where the applications are stored.
   * @param queue where all sockets will be stored.
   */

  /// @brief Sets the vector of applications.
  /// @param applications the applications vector.
  void setAppsQueue(std::vector<HttpApp*> applications);

  /// @brief Sets the vector of models
  /// @param models the model vector.
  void setModels(std::vector<Model*> models);
};

#endif  // HTTPCONNECTIONHANDLER_H
