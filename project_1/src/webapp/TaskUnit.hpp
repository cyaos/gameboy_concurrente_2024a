// Copyright 2024 Gameboy

#ifndef TASKUNIT_HPP
#define TASKUNIT_HPP

#include <string>
#include <vector>

#include "HttpRequest.hpp"
#include "Structs.hpp"

/// @brief struct that contains the data to be processed by factCalculators.
//  struct FactInputStruct {
typedef struct element {
  /// Vector with the prime factorization of the number.
  std::vector<std::int64_t> arrayFact;

  /// A number to be factorized:
  std::int64_t inputNumber = 0;

  /// Used for tracing, has an ID of the HttpRequest where it came from.
  std::int64_t requestNumber = 0;

  /// Used for tracing, has an ID equal to its order in the queue, used for
  /// ordering the data for the output to the user.
  std::int64_t inputPosition = 0;

  /// Total of values in the request where the input came from, used to check if
  /// the request is completed for dispatching or not.
  std::int64_t requestSize = 0;

  /// Struct that contains a reference to the socket, HttpRequest and the
  /// HttpResponse where it came from.
  HttpPackage httpPackage;

  /// Boolean to check if the entry is valid or not.
  bool valid = 0;
} element_t;

/// @brief struct that contains the data to be processed by goldCalculators.
struct GoldInputStruct {
  // TODO(you): Implementar los datos necesarios para Goldbach.
};

#endif  // TASKUNIT_HPP
