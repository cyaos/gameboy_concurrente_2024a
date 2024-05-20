#include <vector>
#include <cmath>
#include <iostream>
#include <utility>
#include "Model.hpp"


class FactModel : public Model{
 private:
  int64_t number;
  std::vector<int64_t> factors;
  std::vector<int64_t> powers;
 public:
  FactModel(/*int64_t n*/):
  Model()
  //number(n)
  {
  }

  // FactModel(const FactModel& other) : 
  // Model(),
  // number(other.number)
  // {
  // }

  // FactModel(FactModel&& other) noexcept : 
  // Model(),
  // number(other.number) {
  //   other.number = 0;
  // }

  // FactModel& operator=(const FactModel& other) {
  //   if (this == &other) {
  //     return *this; 
  //   }
  //   number = other.number;
  //   return *this;
  // }

  // FactModel& operator=(FactModel&& other) noexcept {
  //   if (this == &other) {
  //     return *this; // Maneja la autoasignación
  //   }
  //   number = other.number;
  //   other.number = 0;
  //   return *this;
  // }
  ~FactModel(){
  }

 public:

  bool isPrime(int64_t n);
  void findPrimeFact();
  std::vector<int64_t> getPowers();
  std::vector<int64_t> handleHttpRequest(int64_t n) override;
 private:
  std::vector<int64_t> countFactors();
};