// Copyright 2024 GameBoy

#ifndef FACT_MODEL_HPP
#define FACT_MODEL_HPP

#include <cmath>
#include <iostream>
#include <utility>
#include <vector>

#include "Model.hpp"

class FactModel : public Model {
 private:
    /// This vector constains all the prime factor of the number, ordered from
  /// the smallest to the largest.
  std::vector<int64_t> factors;

  /// This vector contains all the prime factors of the number in the odd places
  /// and contains the times that each factor appeared in the even places, it
  /// goes like this "factor, power, factor, power,..."
  /// example: "2, 3, 5, 1". This is equal to 2x2x2x5 or 2³ x 5¹
  std::vector<int64_t> powers;

 public:
  /// @brief Constructor.
  FactModel(): Model() {}

  /// @brief Destructor.
  ~FactModel() {
    if (this->consumingQueue) {
    this->consumingQueue = nullptr;
  }
    if (this->producingQueue) {
    this->producingQueue = nullptr;
  }
  }

 public:
  /// @brief checks if a number is prime or composite
  /// @param n number to check
  /// @return true if prime, false if composite
  bool isPrime(int64_t n);

  /// @brief find all the prime factors and store them in the vector factor
  /// then calls countFactors() to organize them in the vector powers
  void findPrimeFact();

  /// @brief get the vector of powers
  /// @return the vector powers
  std::vector<int64_t> getPowers();

  /// @brief checks if the number is valid and call the other functions
  /// @return a vector with the factors and their powers if the prime
  /// factorization was succesfull, an empty vector otherwise
  std::vector<int64_t> handleOperation() override;

  /// @brief calls consumeForever
  int run() override;

  /// @brief processes an element from consumingQueue
  /// @param element to process
  void consume(Element_t element) override;

 private:
  /// @brief takes the vector factors and organize them in the way that was
  /// explained and the start of this class
  /// @return the vector powers containing the new result
  std::vector<int64_t> countFactors();
};

#endif  // FACT_MODEL_HPP
