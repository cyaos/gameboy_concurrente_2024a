// Copyright 2024 GameBoy
#include "GoldbachModel.hpp"

#include <cmath>
#include <iostream>
#include <utility>
#include <vector>

int GoldbachModel::run() {
    this -> consumeForever();
  return EXIT_SUCCESS;
}

void GoldbachModel::consume(Element_t element) {
  number = element.inputNumber;
  element.result = handleOperation();
  produce(element);
}


int GoldbachModel::isPrime(int64_t n) {
  // if it's even but not 2
  if (n == 2) {
    return 1;
  }
  if (n % 2 == 0) {
    return 0;
  }

  // iterate from 2 to sqrt n to see if it has any factors
  for (int64_t i = 2; i * i <= n; i++) {
    if (n % i == 0 || n % (i + 2) == 0) {
      return 0;
    }
  }

  return 1;
}

std::vector<int64_t> GoldbachModel::goldbach_odd(int64_t number) {
  // slightly modified from code provided by professor
  std::vector<int64_t> numbers;
  int64_t sumCount = 0;
  for (int64_t a = 2; a < number; a++) {
    if (!isPrime(a)) {
      continue;
    } else {
      for (int64_t b = a; b < number; b++) {
        if (!isPrime(b)) {
          continue;
        } else {
          int64_t c = number - a - b;
          if (c >= b && isPrime(c)) {
            numbers.push_back(a);
            numbers.push_back(b);
            numbers.push_back(c);
            sumCount++;
          }
        }
      }
    }
  }
  // the sumCount is stored after the sums
  numbers.push_back(sumCount);
  return numbers;
}

std::vector<int64_t> GoldbachModel::goldbach_even(int64_t number) {
  // slightly modified from code provided by professor
  std::vector<int64_t> numbers;
  int64_t sumCount = 0;
  for (int64_t a = 2; a < number; a++) {
    if (!isPrime(a)) {
      continue;
    } else {
      int64_t b = number - a;
      if (b >= a && isPrime(b)) {
        // pushes result to numbers vector
        numbers.push_back(a);
        numbers.push_back(b);
        sumCount++;
      }
    }
  }
  // the sumCount is stored after the sums
  numbers.push_back(sumCount);
  return numbers;
}

std::vector<int64_t> GoldbachModel::handleOperation() {
  std::vector<int64_t> results;
  // conjecture is true for all natural numbers greater than 2
  if (number < 2) {
    return results;
  }
  // we check if the number is odd or even and move to the corresponding
  // function
  if (number % 2) {
    results = goldbach_odd(number);
  } else {
    results = goldbach_even(number);
  }
  return results;
}
