// Copyright Gameboy 2024

#ifndef STRUCTS_HPP
#define STRUCTS_HPP

//  #include <inttypes.h>
//  #include <vector>

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Socket.hpp"

/// @brief Struct that stores/encapsulates httpRequests and httpResponses from a
/// socket.
struct HttpPackage {
  // Attributes:

  HttpResponse httpResponsePtr;
  HttpRequest httpRequestPtr;
  Socket socket;

  // Methods:

  /// @brief Constructor by ommision.
  HttpPackage() : httpResponsePtr(socket), httpRequestPtr(socket) {}

  /// @brief Constructor.
  /// @param socket the socket that contains the response and request.
  explicit HttpPackage(const Socket& socket) : httpResponsePtr(socket),
    httpRequestPtr(socket) {
    this -> socket = socket;
  }

  /// @brief Overload of the == operator for comparisons.
  /// @param other The other package.
  /// @return true if they're the same, false otherwise.
  int operator==(const HttpPackage & other) const {
    return this -> socket  == other.socket;
  }
};

#endif  // STRUCTS_HPP
