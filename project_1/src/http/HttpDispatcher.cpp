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

void HttpDispatcher::consume(HttpPackage_t httpPackage) {
  // Extract the key of the web app:
  const std::string& key = this -> extractKey(httpPackage);
  const auto& itr = this -> toQueues.find(key);
  if (itr != this -> toQueues.end()) {
    itr -> second -> enqueue(httpPackage);
  }
}

std::string HttpDispatcher::extractKey(const HttpPackage_t& httpPackage) const {
  std::string uri = httpPackage.httpRequest.getURI();

  return uri.substr(1, 4);  // Susbstring that contains "fact" or "gold".
}

void HttpDispatcher::stop() {
  HttpPackage emptyHttpPackage;  // Stop condition.

  // An empty HttpPackage is enqueued to send a stop condition:
  this -> consumingQueue -> enqueue(emptyHttpPackage);
  this -> waitToFinish();
}
