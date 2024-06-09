// Copyright Gameboy 2024

#ifndef STRUCTS_HPP
#define STRUCTS_HPP

//  #include <inttypes.h>
//  #include <vector>

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Socket.hpp"

/// @brief Struct that stores/encapsulates httpRequests and httpResponses
/// from a socket.
struct HttpPackage {

  // Atributos del struct
  HttpResponse httpResponsePtr;
  HttpRequest httpRequestPtr;
  Socket socket;

  /// @brief Constructor por omision
  HttpPackage() : httpResponsePtr(socket),
    httpRequestPtr(socket) {}

  /// @brief Constructor
  /// @param socket el socket que contiene el request y el response
  explicit HttpPackage(const Socket& socket) : httpResponsePtr(socket),
    httpRequestPtr(socket) {
    this->socket = socket;
  }

  /// @brief Overload del operador == para comparaciónes entre
  /// packets.
  /// @param other El otro paquete
  /// @return un entero que significa true o false.
  int operator==(const HttpPackage & other) const {
    return this->socket  == other.socket;
  }

};

#endif  // STRUCTS_HPP
