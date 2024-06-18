// Copyright 2024 GameBoy

#include "HttpDispatcher.hpp"

HttpDispatcher::HttpDispatcher() {
  this -> createOwnQueue();  // Method included in the 'Consumer' class.
}

HttpDispatcher::~HttpDispatcher() {
  // Deletes the consumingQueue and turns it into a nullptr:
  if (this -> getConsumingQueue()) {
    delete this -> getConsumingQueue();
    this -> setConsumingQueue(nullptr);
  }
}

int HttpDispatcher::run() {
  this -> consumeForever();

  return EXIT_SUCCESS;
}

void HttpDispatcher::consume(HttpPackage httpPackage) {
  // Extract the key of the web app:
  const std::string& applicationKey = this -> extractKey(httpPackage);

  const auto& itr = this -> toQueues.find(applicationKey);

  if (itr != this -> toQueues.end()) {
    // Enter the struct to the sub queue if it is found:
    itr -> second -> enqueue(httpPackage);
  }
}

/*
std::string HttpDispatcher::extractKey(const HttpPackage& httpPackage) const {
  // Stores the entire URI of the HttpRequest in the HttpPackage:
  std::string uriLine = httpPackage.httpRequest.getURI();

  // uri example = /fact/?numbers=9,99,999

  // Stores the position where '/' and '?' chars are located in the URI.
  // Before the numbers of the request and after localhost::[port].
  size_t initialPos = uriLine.find('/');
  size_t finalPos = uriLine.find('?');

  // Stores the sub string between the two positions, that simply should be fact
  // or goldbach.
  std::string applicationKey = uriLine.substr(initialPos+1,
                                                         finalPos-initialPos-1);

  // Returns the sub string that will be used as key to identify the web app:
  return applicationKey;
}*/

std::string HttpDispatcher::extractKey(const HttpPackage& httpPackage) const {
  // uri example = /fact/?numbers=9,99,999
  std::string uri = httpPackage.httpRequest.getURI();

  return uri.substr(1, 4);  // fact or gold
}

void HttpDispatcher::stop() {
  HttpPackage emptyHttpPackage;  // Stop condition.

  // An empty HttpPackage is enqueued to send a stop condition:
  this -> consumingQueue -> enqueue(emptyHttpPackage);
  this -> waitToFinish();
}
