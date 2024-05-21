// Copyright 2024 GameBoy

#include <vector>
#include <cmath>
#include <iostream>
#include "FactModel.hpp"

std::vector<int64_t> FactModel::handleHttpRequest(int64_t n) {
  this->number = n;
  factors.clear();
  powers.clear();

  if (number > 1 && !isPrime(number)) {
    findPrimeFact();
  } else {
    powers.clear();
  }
  return powers;
}

bool FactModel::isPrime(int64_t n) {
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
    if (isPrime(i)) {  // Verifica si el número es primo
      while (number % i == 0) {  // Encuentra todos los factores primos de 'i'
        factors.push_back(i);
        number /= i;
      }
    }
  }

  if (number > 1 && isPrime(number)) {
    // Si queda un factor primo mayor que la raíz cuadrada
    factors.push_back(number);
  }
  powers = countFactors();
}

std::vector<int64_t> FactModel::getPowers() {
  return powers;
}

std::vector<int64_t> FactModel::countFactors() {
  std::vector<int64_t> pow;
  if (factors.empty()) {
    return pow;
  }

  int64_t current_factor = factors[0];
  int64_t count = 0;

  for (size_t i = 0; i < factors.size(); ++i) {
    if (factors[i] == current_factor) {
      count++;
    } else {
      pow.push_back(current_factor);
      pow.push_back(count);
      current_factor = factors[i];
      count = 1;
    }
  }

  pow.push_back(current_factor);
  pow.push_back(count);

  return pow;
}
