// Copyright 2024 GameBoy

#ifndef MODEL_H
#define MODEL_H

#include <vector>
#include <iostream>

class Model {

 public:
  /// @brief default constructor
  Model() {
  }
  /// pure virtual function, it gets the prime factorization or the goldbach
  /// series depending on the request
  virtual std::vector<int64_t> handleHttpRequest(int64_t n) = 0;
};

#endif
