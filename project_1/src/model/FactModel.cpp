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
  number = element.inputNumber;
  element.result = handleOperation();
  produce(element);
}

std::vector<int64_t> FactModel::handleOperation() {
  // stores the number to make a prime factorization, resets the vectors
  factors.clear();
  powers.clear();
  // Only composite numbers have a prime factorization
  if (number > 1 && !isPrime(number)) {
    // gets the factorization and stores the result in vector powers
    findPrimeFact();
  } else {
    // returns an empty vector if theres no way to get a prime factorization
    powers.clear();
  }
  return powers;
}

bool FactModel::isPrime(int64_t n) {
  // divides n by the previous numbers to check if it has at least one factor
  for (int i = 2; i < n; i++) {
    if (n % i == 0) {
      return false;
    }
  }

  return true;
}

void FactModel::findPrimeFact() {
  int64_t start = 2;
  int64_t end = std::sqrt(number);

  for (int64_t i = start; i <= end; i++) {
    if (isPrime(i)) {            // Verify if the factor is prime.
      while (number % i == 0) {  // Get all the prime factors of 'i'.
        factors.push_back(i);
        number /= i;
      }
    }
  }

  if (number > 1 && isPrime(number)) {
    // If there's one factor left:
    factors.push_back(number);
  }

  // Reorganize the factors:
  powers = countFactors();
}

std::vector<int64_t> FactModel::getPowers() {
  return powers;
}

std::vector<int64_t> FactModel::countFactors() {
  // Temporary vector:
  std::vector<int64_t> pow;

  if (factors.empty()) {
    // If empty, returns an empty vector:
    return pow;
  }

  // this factor is going to be compared:
  int64_t current_factor = factors[0];
  int64_t count = 0;
  for (size_t i = 0; i < factors.size(); ++i) {
    if (factors[i] == current_factor) {
      // Count the times the current factor has apeared:
      count++;
    } else {
      // Store the compared factor and the times it appeared:
      pow.push_back(current_factor);
      pow.push_back(count);

      // Go to the next factor:
      current_factor = factors[i];

      // Reset the count:
      count = 1;
    }
  }

  // stores the last factor and its count:
  pow.push_back(current_factor);
  pow.push_back(count);

  return pow;
}
