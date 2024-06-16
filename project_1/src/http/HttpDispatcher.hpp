// Copyright 2024 GameBoy

#ifndef HTTPDISPATCHER_H
#define HTTPDISPATCHER_H

#include <iostream>
#include <string>

#include "Dispatcher.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Queue.hpp"
#include "Socket.hpp"
#include "Structs.hpp"

class HttpDispatcher : public Dispatcher<std::string, HttpPackage> {
 private:
  // ...

 public:
  /// @brief Constructor.
  HttpDispatcher();

  /// @brief Destructor.
  ~HttpDispatcher();

  /// @brief Starts the consumeForever method.
  /// @return EXIT_SUCCESS when consumeForever method ends its execution.
  int run() override;

  /// @brief Inserts data to the respective web app queue depending on the value
  /// of the extracted key.
  /// @details Overrides the method to process any data extracted from the Queue
  /// @param httpPackage Received HttpPackage.
  void consume(HttpPackage httpPackage) override;

  /// @brief Extract the key of the web app in the received URI.
  /// @param HttpPackage Contains a HttpRequest and a HttpResponse.
  /// @return string with the extracted key of the web app.
  std::string extractKey(const HttpPackage& httpPackage) const override;

  /// @brief Sends a stop condition to the consumeForever method.
  void stop();
};

#endif  // HTTPDISPATCHER_H
