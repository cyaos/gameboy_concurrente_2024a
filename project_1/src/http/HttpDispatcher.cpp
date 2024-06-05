// Copyright 2024 GameBoy

#include "HttpDispatcher.hpp"

int HttpDispatcher::run() {
  this -> consumeForever();

  // TODO(Any): condición de parada.
  return 0;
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
