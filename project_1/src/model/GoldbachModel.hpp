// Copyright 2024 GameBoy

#ifndef GOLDBACHMODEL_HPP
#define GOLDBACHMODEL_HPP

#include <cmath>
#include <iostream>
#include <utility>
#include <vector>

#include "Model.hpp"

class GoldbachModel : public Model {
 public:
  GoldbachModel() : Model() {}

  ~GoldbachModel() {
    if (this->consumingQueue) {
    this->consumingQueue = nullptr;
  }
    if (this->producingQueue) {
    this->producingQueue = nullptr;
  }
  }

 public:
  /// @brief checks if a number is prime
  /// @param n number being checked
  /// @return 1 if the number is prime, 0 otherwise
  int isPrime(int64_t n);

  /// @brief finds Goldbach sum for an odd number
  /// @param number the user input
  /// @return vector containing all the solutions
  std::vector<int64_t> goldbach_odd(int64_t number);

  /// @brief finds Goldbach sum for an even number
  /// @param number the user input
  /// @return vector containing all the solutions
  std::vector<int64_t> goldbach_even(int64_t number);

  /// @brief decides which goldbach function to call
  /// @return vector containing all the solutions the
  ///         goldbach function returned
  std::vector<int64_t> handleOperation() override;
  int run() override;
  void consume(Element_t element) override;
};

#endif  // GOLDBACHMODEL_HPP
