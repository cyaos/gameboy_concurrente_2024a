// Copyright 2024 GameBoy

#include "HttpDispatcher.hpp"

HttpDispatcher::HttpDispatcher() {
  // Esta función se encuentra en la clase consumer.
  this->createOwnQueue();
}

HttpDispatcher::~HttpDispatcher() {
  // Elimina la cola actual y la vuelve en un nullptr
  if (this->getConsumingQueue()) {
    delete this->getConsumingQueue();
    this->setConsumingQueue(nullptr);
  }
}

int HttpDispatcher::run() {
  this -> consumeForever();
  // La condición de salida se hace en el stop();
  return EXIT_SUCCESS;
}

std::string HttpDispatcher::extractKey(const HttpPackage& data) const {
  std::string applicationKey;
  // Guarda la URI completa del httpRequest en el paquete
  std::string uriLine = data.httpRequestPtr.getURI();
  // Guarda la posición donde se encuentra el / y el ?
  // Osea, despues del localhost::[port] y antes de los numeros
  // en request
  size_t initialPos = uriLine.find('/');
  size_t finalPos = uriLine.find('?');
  // Se guarda la subcadena entre las dos posiciónes, que deberia
  // ser simplemente fact o goldbach
  applicationKey = uriLine.substr(initialPos+1, finalPos-initialPos-1);

  // Se retorna la sub-cadena que se utilizara para identificar la applicación
  return applicationKey;
}

void HttpDispatcher::consume(HttpPackage data) {}
void HttpDispatcher::stop() {}


/*std::string HttpDispatcher::exctractKey(const requestResponse_t &rq) const {
  std::string uri = rq.HttpRequest.getURI();
  // If the request starts with "fact/" is for this web app:
  // El key llega hasta el primer "/".
  if (uri.rfind("/fact/fact", 0) == 0) {
    // Recorrer todas las webapps:

    return true;
  }
}*/
