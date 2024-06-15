// Copyright 2024 GameBoy

#ifndef SOLVER_HPP
#define SOLVER_HPP

#include <string>

#include "Assembler.hpp"
#include "FactModel.hpp"
#include "GoldbachModel.hpp"
#include "Structs.hpp"

class Solver : public Assembler<std::string, HttpPackage_t> {
 private:
  //  int64_t threadNum;

 public:
  //  Solver(int64_t threadNum);
  Solver();

  ~Solver();

  int run() override;
};

#endif  // SOLVER_HPP
