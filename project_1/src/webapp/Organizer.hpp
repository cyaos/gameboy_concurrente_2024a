// Copyright 2024 GameBoy

#ifndef ORGANIZER_HPP
#define ORGANIZER_HPP

#include <iostream>
#include <vector>
#include <map>

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Structs.hpp"
#include "Dispatcher.hpp"
#include "Queue.hpp"
#include "Socket.hpp"
#include "Assembler.hpp"

class Organizer : public Assembler<Element_t, std::vector<Element_t>>{
 private:
  /// map that contains vectors of e
  std::map<int64_t, std::vector<Element_t>> * results;

 public:
  /// @brief Constructor. Receives the consuming queue and the maximum amount
  /// of keys.
  Organizer();

  /// @brief Destructor.
  ~Organizer();

  /// @brief Starts the consumeForever method.
  /// @return EXIT_SUCCESS when consumeForever method ends its execution.
  int run() override;

  /// @brief Inserts data to the respective results queue depending on the value
  /// of the extracted key.
  /// @details Overrides the method to process any data extracted from the Queue
  /// @param element Element received from calculators.
  void consume(Element_t element) override;

  /// @brief Sends a stop condition to the consumeForever method.
  void stop();
};
#endif
