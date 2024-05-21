#include "GoldbachModel.hpp"

#include <cmath>
#include <iostream>
#include <utility>
#include <vector>

int64_t number;

GoldbachModel::~GoldbachModel() {}

int isPrime(int64_t n) {
  //adapted from https://www.geeksforgeeks.org/introduction-to-primality-test-and-school-method/
  // returns true for the two multiples of 2 and 3 that are prime
  if (n <= 3) {
    return 1;
  }

  // returns false for multiples of 2 and 3
  if (n % 2 == 0 || n % 3 == 0) {
    return 0;
  }
  // Check potential factors from 5 to sqrt(n)
  for (int64_t i = 5; i * i <= n; i += 6) {
    if (n % i == 0 || n % (i + 2) == 0) {
      return 0;
    }
  }

  return true;
}

std::vector<int64_t> GoldbachModel::goldbach_odd(int64_t number) {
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

  // we store a -1 to signal this was an odd number
  numbers.push_back((int64_t)-1);
}

std::vector<int64_t> GoldbachModel::goldbach_even(int64_t number) {
  std::vector<int64_t> numbers;
  int64_t sumCount = 0;
  for (int64_t a = 2; a < number; a++) {
    if (!isPrime(a)) {
      continue;
    } else {
      int64_t b = number - a;
      if (b >= a && isPrime(b)) {
        numbers.push_back(a);
        numbers.push_back(b);
        sumCount++;
      }
    }
  }
  // the sumCount is stored after the sums
  numbers.push_back(sumCount);

  // we store a -2 to signal this was an even number
  numbers.push_back((int64_t)-2);
}

std::vector<int64_t> GoldbachModel::handleHttpRequest(int64_t n) {
  std::vector<int64_t> results;
  //conjecture is true for all natural numbers greater than 2 
  if (n < 2) {
    return results;
  }
  //we check if the number is odd or even and move to the corresponding function
  if (n % 2) {
    results = goldbach_odd(n);
  } else {
    results = goldbach_even(n);
  }
  return results;
}
