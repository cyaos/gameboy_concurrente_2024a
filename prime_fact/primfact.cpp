#include <vector>
#include <cmath>
#include <iostream>

bool isPrime(int64_t n){
  for (int i = 2; i < n; i++){
    if (n % i == 0){
      return false;
    }
  }
  return true;
}

void findPrimeFact(int64_t start, int64_t end, int64_t number, std::vector<int64_t>& factors) {
  for (int64_t i = start; i <= end; i++) {
    if (isPrime(i)) {  // Verifica si el número es primo
      while (number % i == 0) {  // Encuentra todos los factores primos de 'i'
        factors.push_back(i);
        number /= i;
      }
    }
  }

  if (number > 1 && isPrime(number)) {  // Si queda un factor primo mayor que la raíz cuadrada
    factors.push_back(number);
  }
}

std::vector<int64_t> countFactors(const std::vector<int64_t>& factors) {
    std::vector<int64_t> powers;
    if (factors.empty()) {
        return powers;
    }

    int64_t current_factor = factors[0];
    int64_t count = 0;

    for (size_t i = 0; i < factors.size(); ++i) {
        if (factors[i] == current_factor) {
            count++;
        } else {
            powers.push_back(current_factor);
            powers.push_back(count);
            current_factor = factors[i];
            count = 1;
        }
    }

    // Añadir el último factor y su cuenta
    powers.push_back(current_factor);
    powers.push_back(count);

    return powers;
}

int main (){
  int64_t n;
  std::cin >> n;
  //bool prime = is_prime(n);

  std::vector<int64_t> factors;
  std::vector<int64_t> powers;

  if(n == 1){
    powers.push_back(1);
    powers.push_back(1);
  } else if (n > 1 && isPrime(n)){
    powers.push_back(n);
    powers.push_back(1);
  } else if (n > 1 && !isPrime(n)){
    findPrimeFact(2, std::sqrt(n), n, factors);
    powers = countFactors(factors);
  }

  for (int64_t factor : factors){
    std::cout << factor << " ";
  }
  std::cout << std::endl;

  for (int64_t power : powers){
    std::cout << power << " ";
  }
  std::cout << std::endl;

  return 0;
}

