// Copyright 2024 GameBoy

#include "HttpDispatcher.hpp"

HttpDispatcher::HttpDispatcher() {
  // Method included in the Consumer class.
  this -> createOwnQueue();
}

HttpDispatcher::~HttpDispatcher() {
  // Deletes the consumingQueue and turns it into a nullptr.
  if (this -> getConsumingQueue()) {
    delete this -> getConsumingQueue();
    this -> setConsumingQueue(nullptr);
  }
}

int HttpDispatcher::run() {
  this -> consumeForever();

  return EXIT_SUCCESS;
}

std::string HttpDispatcher::extractKey(const HttpPackage& data) const {
  std::string applicationKey;

  // Stores the entire URI of the httpRequest in the package:
  std::string uriLine = data.httpRequestPtr.getURI();

  // Stores the position where '/' and '?' chars are located in the URI.
  // Before the numbers of the request and after localhost::[port].
  size_t initialPos = uriLine.find('/');
  size_t finalPos = uriLine.find('?');

  // Stores the sub string between the two positions, that simply should be fact
  // or goldbach.
  applicationKey = uriLine.substr(initialPos+1, finalPos-initialPos-1);

  // Returns the sub string that will be used to identify the web app.
  return applicationKey;
}

void HttpDispatcher::consume(HttpPackage data) {
  // Extracts the key of the web app:
  const std::string& applicationKey = this -> extractKey(data);

  const auto& itr = this -> toQueues.find(applicationKey);
  if (itr != this -> toQueues.end()) {
    // Enter the struct to the sub queue if it is found:
    itr -> second -> enqueue(data);
  }
}

void HttpDispatcher::stop() {
  HttpPackage emptyHttpPackage;

  // An empty HttpPackage is enqueued to send a stop condition.
  this -> consumingQueue -> enqueue(emptyHttpPackage);
  this -> waitToFinish();
}

/*std::string HttpDispatcher::exctractKey(const requestResponse_t &rq) const {
  std::string uri = rq.HttpRequest.getURI();
  // If the request starts with "fact/" is for this web app:
  // El key llega hasta el primer "/".
  if (uri.rfind("/fact/fact", 0) == 0) {
    // Recorrer todas las webapps:

    return true;
  }
}*/
