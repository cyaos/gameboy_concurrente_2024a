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

  /// @brief Empieza el consumer forever
  /// @return EXIT_SUCCESS cuando consumeForever termina
  int run() override;

  /// @brief Consigue la clave de la applicación en la URI
  /// @param data Contiene al httpRequest y httpResponse
  /// @return la clave de la applicación en una cadena
  std::string extractKey(const HttpPackage& data) const override;

  /// @brief Inserta la data a la cola respectiva de la applicación 
  /// que corresponde a la clave
  /// @details Se hace override al metodo para procesar cualquier dato
  /// extraida del queue
  /// @param data 
  void consume(HttpPackage data) override;

  /// @brief Envia una condicion de parada a consumeForever
  void stop();
};

#endif  // HTTPDISPATCHER_H
