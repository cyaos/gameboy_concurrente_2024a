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

  /**/
  /// @brief Constructor by ommision.
  HttpPackage() : id(0), socket(), httpResponse(socket), httpRequest(socket) {}

  /// @brief Constructor.
  /// @param socket the socket that contains the request and response.
  HttpPackage(const Socket& socket, int64_t id)
      : id(id), httpResponse(socket), httpRequest(socket) {
        this->socket = socket;
      }

  /// @brief Overload of the == operator for comparisons.
  /// @param other The other package.
  /// @return true if they're the same, false otherwise.
  int operator==(const HttpPackage& other) const {
    return this -> socket == other.socket;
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

  size_t size;
  /// where does the response need to be sent
  // HttpPackage_t package;

  Element(int64_t id, int64_t inputNumber, int64_t order, int64_t size)
      : id(id), inputNumber(inputNumber), order(order), size(size) {}

  Element() : id(-1), inputNumber(0), order(0), size(0) {}

  bool operator==(const Element& other) const {
    return ((this -> id == other.id) &&
            (this -> inputNumber == other.inputNumber) &&
            (this -> order == other.order) && (this -> size == other.size));
  }

  /// Used for tracing, has an ID of the HttpRequest where it came from.
  // std::int64_t requestNumber = 0;

  /// Used for tracing, has an ID equal to its order in the queue, used for
  /// ordering the data for the output to the user.
  // std::int64_t inputPosition = 0;

  /// Total of values in the request where the input came from, used to check if
  /// the request is completed for dispatching or not.
  // std::int64_t requestSize = 0;

  /// Struct that contains a reference to the socket, HttpRequest and the
  /// HttpResponse where it came from.
  // HttpPackage httpPackage;

  /// Boolean value to check if the entry is valid or not.
  // bool valid = 0;
} Element_t;

#endif  // STRUCTS_HPP
