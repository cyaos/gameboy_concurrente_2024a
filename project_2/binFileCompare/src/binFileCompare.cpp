// Copyright Gameboy 2024

// ./bin/binFileCompare ./plate001.bin ./plate002.bin 1

//--------------------------------------------------------------------------
#include <unistd.h>
#include <inttypes.h>

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

//--------------------------------------------------------------------------
/**
 * @brief Verify if two binary files are the same or not.
 * @param binaryPath1 Path of the first binary file.
 * @param binaryPath2 path of the second binary file.
 * @param epsilon Error margin.
 * @return True if the files are the same, false otherwise.
*/
bool compareBinaryFiles(std::string binaryPath1, std::string binaryPath2,
    double epsilon);

//--------------------------------------------------------------------------
int main(int argc, char* argv[]) {
  if (argc == 4) {
    // Initialize local variables:
    std::string binaryPath1 = argv[1];
    std::string binaryPath2 = argv[2];
    double epsilon = std::stod(argv[3]);

    if (compareBinaryFiles(binaryPath1, binaryPath2, epsilon) == true) {
      std::cout << "The binary files are the same.\n";

    } else {
      std::cout << "The binary files are not the same.\n";
    }

  } else {
    std::cerr << "ERROR: Invalid number of program arguments.\n";
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

//--------------------------------------------------------------------------
bool compareBinaryFiles(std::string binaryPath1, std::string binaryPath2,
    double epsilon) {
  std::ifstream file1(binaryPath1, std::ios::binary);
  std::ifstream file2(binaryPath2, std::ios::binary);

  if (!file1.is_open()) {
    std::cerr << "Error opening input file 1 " << binaryPath1 << "\n";
    exit(EXIT_FAILURE);
  }

  if (!file2.is_open()) {
    std::cerr << "Error opening input file 2 " << binaryPath2 << "\n";
    exit(EXIT_FAILURE);
  }

  size_t rows1, cols1, rows2, cols2 = 0;

  // Input binary file 1:
  file1.read(reinterpret_cast<char*>(&rows1), sizeof(rows1));
  file1.read(reinterpret_cast<char*>(&cols1), sizeof(cols1));

  // Input binary file 2:
  file2.read(reinterpret_cast<char*>(&rows2), sizeof(rows2));
  file2.read(reinterpret_cast<char*>(&cols2), sizeof(cols2));

  // If the matrices don't have the same dimensions:
  if (rows1 != rows2 || cols1 != cols2) {
    return false;
  }

  std::vector<std::vector<double>> matriz1(rows1, std::vector<double>(cols1));
  std::vector<std::vector<double>> matriz2(rows1, std::vector<double>(cols1));

  for (size_t row = 0; row < rows1; ++row) {
    for (size_t col = 0; col < cols1; ++col) {
      double number1 = 0.0, number2 = 0.0;

        file1.read(reinterpret_cast<char*>(&number1), sizeof(number1));
        file2.read(reinterpret_cast<char*>(&number2), sizeof(number2));

        matriz1[row][col] = number1;
        matriz2[row][col] = number2;

        if (std::fabs(matriz2[row][col] - matriz1[row][col]) > epsilon) {
          return false;
        }
      }
    }

  return true;
}

//--------------------------------------------------------------------------
