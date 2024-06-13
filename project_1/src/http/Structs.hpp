// Copyright Gameboy 2024

#ifndef STRUCTS_HPP
#define STRUCTS_HPP

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Socket.hpp"

/// @brief Encapsulates httpRequests and httpResponses from a socket. Is the
// product produced by a given HttpConnectionHandler.
typedef struct HttpPackage {
  // Attributes:

  Socket socket;
  HttpResponse httpResponse;
  HttpRequest httpRequest;

  // Methods:

  /// @brief Constructor by ommision.
  HttpPackage() : httpResponse(socket), httpRequest(socket) {}

  /// @brief Constructor.
  /// @param socket the socket that contains the request and response.
  explicit HttpPackage(const Socket& socket) : httpResponse(socket),
    httpRequest(socket) {
    this -> socket = socket;
  }

  /// @brief Overload of the == operator for comparisons.
  /// @param other The other package.
  /// @return true if they're the same, false otherwise.
  int operator==(const HttpPackage & other) const {
    return this -> socket  == other.socket;
  }
} HttpPackage_t;

#endif  // STRUCTS_HPP
