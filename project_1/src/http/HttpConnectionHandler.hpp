// Copyright 2024 GameBoy

#ifndef HTTPCONNECTIONHANDLER_H
#define HTTPCONNECTIONHANDLER_H

#include <vector>

#include "Assembler.hpp"
#include "common.hpp"
//  #include "Consumer.hpp"
#include "HttpApp.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Socket.hpp"
#include "Structs.hpp"
#include "HttpDispatcher.hpp"
#include "Sender.hpp"

/// @brief HTTPconnection handles connections from a queue.

//  class HttpConnectionHandler : public Consumer<Socket> {
class HttpConnectionHandler : public Assembler<Socket, HttpPackage_t> {
 private:
  /// Chain of apps:
  std::vector<HttpApp*> applications;
  Sender * sender;
  /// Vector with the numbers inserted by the user.
  std::vector<int64_t> number;
  /// Identifies the handler
  int64_t * ID;
  HttpDispatcher * httpDispatcher = nullptr;
  std::mutex mutex;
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
  bool handleHttpRequest(HttpPackage_t package);

  /**
   * @brief Route that provide an answer according to the URI value.
   * @details Example: how numbers and homepage are not handled the same way.
   * @param httpRequest the request that will be routed.
   * @param httpResponse the response made by the application.
   */
  bool route(HttpPackage_t package);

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
   * @param socket socket to be processed.
   */
  void consume(Socket socket) override;

 public:
  /// @brief Sets the vector of applications.
  /// @param applications the applications vector.
  void setAppsQueue(std::vector<HttpApp*> applications);

  void setID(int64_t * num);
  int64_t * getID();
  void setDispatcher(HttpDispatcher* dispatcher);
  HttpDispatcher* getDispatcher();
  void setSender(Sender * sender);
};

#endif  // HTTPCONNECTIONHANDLER_H
