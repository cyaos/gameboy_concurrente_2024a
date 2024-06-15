// Copyright 2024 GameBoy
#ifndef SOLVER_HPP
#define SOLVER_HPP

#include "Thread.hpp"
#include "model/FactModel.hpp"
#include "model/GoldbachModel.hpp"

class Solver : public Thread{
 private:
  int64_t threadNum;
 public:
  Solver(int64_t threadNum);
  int run() override;
};

#endif
