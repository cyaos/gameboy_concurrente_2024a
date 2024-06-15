// Copyright 2024 GameBoy

#include "Solver.hpp"

//  Solver::Solver(int64_t threadNum): Thread(), threadNum(threadNum) {}

Solver::Solver() {}

Solver::~Solver() {}

int Solver::run() {
  this -> consumeForever();
  return EXIT_SUCCESS;
}
