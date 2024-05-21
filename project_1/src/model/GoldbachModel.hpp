#include <vector>
#include <cmath>
#include <iostream>
#include <utility>
#include "Model.hpp"


class GoldbachModel : public Model{
 private:
  int64_t number;
  std::vector<int64_t> aVect;
  std::vector<int64_t> bVect;

 public:
  GoldbachModel():
  Model()
  {
  }

  ~GoldbachModel(){
  }

 public:

  bool isPrime(int64_t n);
  std::vector<int64_t> goldbach_odd(int64_t number);
  std::vector<int64_t> goldbach_even(int64_t number);
  std::vector<int64_t> handleHttpRequest(int64_t n) override;
};