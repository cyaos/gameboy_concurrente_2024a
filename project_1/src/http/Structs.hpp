// Copyright Gameboy 2024

#ifndef STRUCTS_HPP
#define STRUCTS_HPP

#include <vector>

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Socket.hpp"

/// @brief Encapsulates httpRequests and httpResponses from a socket. Is the
// product produced by a given HttpConnectionHandler.
/*typedef struct HttpPackage {
  // Attributes:

  Socket socket;
  HttpResponse httpResponse;
  HttpRequest httpRequest;
  int64_t id;

  // Methods:

  /// @brief Constructor by ommision.
  HttpPackage() : httpResponse(socket), httpRequest(socket) {}

  /// @brief Constructor.
  /// @param socket the socket that contains the request and response.
  explicit HttpPackage(const Socket& socket, int64_t id)
      : httpResponse(socket), httpRequest(socket), socket(socket), id(id) {}

  /// @brief Overload of the == operator for comparisons.
  /// @param other The other package.
  /// @return true if they're the same, false otherwise.
  int operator==(const HttpPackage& other) const {
    return this->socket == other.socket;
  }
} HttpPackage_t;*/

typedef struct HttpPackage {
  // Attributes:
  bool isFact;
  int64_t id;
  Socket socket;
  HttpResponse httpResponse;
  HttpRequest httpRequest;

  // Methods:

  /// @brief Constructor by ommision.
  HttpPackage() : id(0), socket(), httpResponse(socket), httpRequest(socket) {}

  /// @brief Constructor.
  /// @param socket the socket that contains the request and response.
  /// @param id id of the connection handler that made the request.
  HttpPackage(const Socket& socket, int64_t id)
      : id(id), httpResponse(socket), httpRequest(socket) {
    this->socket = socket;
  }

  /// @brief Overload of the == operator for comparisons.
  /// @param other The other package.
  /// @return true if they're the same, false otherwise.
  int operator==(const HttpPackage& other) const {
    return this->socket == other.socket;
  }
} HttpPackage_t;

/// @brief struct that contains the data to be processed by factCalculators.
//  struct FactInputStruct {
typedef struct Element {
  int64_t id;
  /// A number to be :
  int64_t inputNumber;
  /// Vector with the  of the number.
  std::vector<int64_t> result;
  /// position of the numper in the input
  int64_t order;
  // Size of the request
  size_t size;

  /// @brief Constructor
  /// @param id the request ID
  /// @param inputNumber the number to be processed
  /// @param order the position in the request
  /// @param size request size
  Element(int64_t id, int64_t inputNumber, int64_t order, int64_t size)
      : id(id), inputNumber(inputNumber), order(order), size(size) {}

  /// @brief Constructor by omision
  Element() : id(-1), inputNumber(0), order(0), size(0) {}

  /// @brief Overload of the == operator for comparisons.
  /// @param other element were comparing against
  /// @return true if attributes are the same

  bool operator==(const Element& other) const {
    return ((this->id == other.id) &&
            (this->inputNumber == other.inputNumber) &&
            (this->order == other.order) && (this->size == other.size));
  }
} Element_t;

#endif  // STRUCTS_HPP
