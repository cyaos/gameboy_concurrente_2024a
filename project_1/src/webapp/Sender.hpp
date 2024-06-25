// Copyright 2024 GameBoy

#ifndef SENDER_HPP
#define SENDER_HPP

#include <iostream>
#include <string>
#include <vector>
#include <map>

#include "Consumer.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Queue.hpp"
#include "Socket.hpp"
#include "Structs.hpp"

class Sender : public Consumer<std::vector<Element_t>> {
 private:
  std::map<int64_t, HttpPackage_t> * packageMap;

 public:
  /// @brief Constructor. queue and httpPackage are set manually later on.
  Sender();

  /// @brief Destructor.
  ~Sender();

  /// @brief Starts the consumeForever method.
  /// @return EXIT_SUCCESS when consumeForever method ends its execution.
  int run() override;

  /// @brief Reads results of the queue into an html string
  /// @details When it reaches Element->size it sends html response
  /// @param element element containing a result corresponding to the current
  /// httppackage.
  void consume(std::vector<Element_t> result) override;

  /// @brief Builds a string of html code with the information from Element for
  /// factorial webapp
  /// @details turns the results vector into a string and formats it
  /// @param element contains the results of this number and other information
  void buildHtmlFact(Element_t element, HttpPackage_t package);

  /// @brief Get access to the package where the sender will build and send the
  /// httppackage
  /// @param httpPackage the package to handle
  // inline void setHttpPackage(const HttpPackage_t& httpPackage) {
  //   this->httpPackage = httpPackage;
  // }
  /// @brief Get access to the package where the sender will build and send the
  /// httppackage
  /// @param httpPackage the package to handle
  // inline void setApp(int64_t appCode) { this->targetApp = appCode; }

  /// @brief Builds a string of html code with the information from Element for
  /// goldbach
  /// @details turns the results vector into a string and formats it
  /// @param element contains the results of this number and other information
  void buildHtmlGold(Element_t element, HttpPackage_t package);

  /// @brief Sends a stop condition to the consumeForever method.
  void stop();

  /// @brief adds a package to the package map that stores all pending packages
  /// @param package is the package that is waiting its turn
  void addPackage(HttpPackage_t package);
};
#endif
