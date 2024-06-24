// Copyright 2024 GameBoy

#include <cmath>
#include <iostream>
#include <vector>

#include "FactModel.hpp"

int FactModel::run() {
    this -> consumeForever();
  return EXIT_SUCCESS;
}

void FactModel::consume(Element_t element) {
  this -> number = element.inputNumber;
  element.result = this -> handleOperation();
  this -> produce(element);
}

std::vector<int64_t> FactModel::handleOperation() {
  // Store the number to make a prime factorization, resets the vectors:
  this -> factors.clear();
  this -> powers.clear();
  // Only composite numbers have a prime factorization
  if (this -> number > 1 && !isPrime(this -> number)) {
    // Get the factorization and stores the result in vector powers:
    this -> findPrimeFact();
  } else {
    // Return an empty vector if theres no way to get a prime factorization:
    this -> powers.clear();
  }

  return powers;
}

bool FactModel::isPrime(int64_t n) {
  // Divide n by the previous numbers to check if it has at least one factor:
  for (int i = 2; i < n; i++) {
    if (n % i == 0) {
      return false;
    }
  }

  return true;
}

void FactModel::findPrimeFact() {
  int64_t start = 2;
  int64_t end = std::sqrt(this -> number);

  for (int64_t i = start; i <= end; i++) {
    if (isPrime(i)) {            // Verify if the factor is prime.
      while (this -> number % i == 0) {  // Get all the prime factors of 'i'.
        this -> factors.push_back(i);
        this -> number /= i;
      }
    }
  }

  if (number > 1 && isPrime(number)) {
    // If there's one factor left:
    this -> factors.push_back(number);
  }

  // Reorganize the factors:
  this -> powers = countFactors();
}

std::vector<int64_t> FactModel::getPowers() {
  return this -> powers;
}

std::vector<int64_t> FactModel::countFactors() {
  // Temporary vector:
  std::vector<int64_t> pow;

  if (this -> factors.empty()) {
    // If empty, returns an empty vector:
    return pow;
  }

  // this factor is going to be compared:
  int64_t current_factor = factors[0];
  int64_t count = 0;
  for (size_t i = 0; i < this -> factors.size(); ++i) {
    if (this -> factors[i] == current_factor) {
      // Count the times the current factor has apeared:
      count++;
    } else {
      // Store the compared factor and the times it appeared:
      pow.push_back(current_factor);
      pow.push_back(count);

      // Go to the next factor:
      current_factor = this -> factors[i];

      // Reset the count variable:
      count = 1;
    }
  }

  // stores the last factor and its count:
  pow.push_back(current_factor);
  pow.push_back(count);

  return pow;
}
