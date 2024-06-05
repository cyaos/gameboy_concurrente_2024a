// Copyright Gameboy 2024

#ifndef STRUCTS_HPP
#define STRUCTS_HPP

//  #include <inttypes.h>
//  #include <vector>

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Socket.hpp"

//  Struct that stores/encapsulates httpRequests and httpResponses.
typedef struct requestResponse {
  HttpRequest* httpRequestPtr;
  HttpResponse* httpResponsePtr;

    public:
      // Default constructor.
      /*
      requestResponse(HttpRequest* httpRequestPtr = nullptr,
                      HttpResponse* httpResppnsePtr = nullptr)
      //
      : HttpRequest(httpRequestPtr)
      , HttpResponse(httpResponsePtr) {}*/

      requestResponse(void) {
        this -> httpRequestPtr = nullptr;
        this -> httpResponsePtr = nullptr;
      }

      // Operator overload to check stop condition.
      inline bool operator==(const requestResponse &other) const {
          return this -> httpRequestPtr == other.httpRequestPtr
          && this -> httpResponsePtr == other.httpResponsePtr;
    }
} requestResponse_t;

#endif  // STRUCTS_HPP
