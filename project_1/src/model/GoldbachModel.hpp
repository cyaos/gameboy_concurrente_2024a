// Copyright 2024 GameBoy
#include <cmath>
#include <iostream>
#include <utility>
#include <vector>

#include "Model.hpp"

class GoldbachModel : public Model {
 private:
  // int64_t number;
  std::vector<int64_t> aVect;
  std::vector<int64_t> bVect;

 public:
  GoldbachModel() : Model() {}

  ~GoldbachModel() {}

 public:
  int isPrime(int64_t);
  std::vector<int64_t> goldbach_odd(int64_t number);
  std::vector<int64_t> goldbach_even(int64_t number);
  std::vector<int64_t> handleHttpRequest(int64_t n) override;
};
