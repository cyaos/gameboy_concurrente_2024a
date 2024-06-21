// Copyright 2024 GameBoy

#ifndef MODEL_H
#define MODEL_H

#include <iostream>
#include <vector>
#include "Structs.hpp"
#include "Assembler.hpp"

class Model : public Assembler<Element_t, Element_t> {
 public:
  int64_t number;

  /// @brief default constructor.
  Model() {}
  /// pure virtual function, it gets the prime factorization or the goldbach
  /// series depending on the request.
  virtual std::vector<int64_t> handleOperation() = 0;
  
};

#endif
