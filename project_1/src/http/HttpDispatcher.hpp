// Copyright 2024 GameBoy

#ifndef HTTPDISPATCHER_H
#define HTTPDISPATCHER_H

#include <string>
#include <iostream>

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
  HttpDispatcher();
  ~HttpDispatcher();

  /// @brief Starts consumeForever.
  /// @return EXIT_SUCCESS when consumeForever ends its execution.
  int run() override;

  /// @brief Extract the key of the web app in the received URI.
  /// @param data Package that contains httpRequest and httpResponse
  /// @return string with the extracted key of the web app.
  std::string extractKey(const HttpPackage& data) const override;

  /// @brief Inserts data to the respective web app queue depending on the value
  /// of the extracted key.
  /// @details Overrides the method to process any data extracted from the Queue
  /// @param data
  void consume(HttpPackage data) override;

  /// @brief Sends a stop condition to the consumeForever method.
  void stop();
};

#endif  // HTTPDISPATCHER_H
