#ifndef SENDER_HPP
#define SENDER_HPP

#include <iostream>
#include <string>

#include "Consumer.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Queue.hpp"
#include "Socket.hpp"
#include "Structs.hpp"

class Sender : public Consumer<Element_t> {  // queue of results for
                                             // the xth calculator
 private:
  int64_t amountConsumed;
  HttpPackage httpPackage;

 public:
  /// @brief Constructor. Receives the consuming queue and the httppackage
  Sender(Queue<Element_t>* consumingQueue, HttpPackage& httpPackage);

  /// @brief Destructor.
  ~Sender();

  /// @brief Starts the consumeForever method.
  /// @return EXIT_SUCCESS when consumeForever method ends its execution.
  int run() override;

  /// @brief Reads results of the queue into an html string
  /// @details When it reaches Element->size it sends html response
  /// @param element element containing a result corresponding to the current
  /// httppackage.
  void consume(Element_t element);

  /// @brief Builds a string of html code with the information from Element
  /// @details turns the results vector into a string and formats it
  /// @param element contains the results of this number and other information
  std::string buildHtml(Element_t element);

  /// @brief Get access to the package where the sender will build and send the
  /// httppackage
  /// @param httpPackage the package to handle
  inline void setHttpPackage(const HttpPackage& httpPackage) {
    this->httpPackage = httpPackage;
  }
  /// @brief Sends a stop condition to the consumeForever method.
  void stop();
};
#endif