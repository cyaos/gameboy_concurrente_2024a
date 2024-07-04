// Copyright [2024] Gameboy

#include <cmath>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>
#include "HeatSimulation.hpp"

int readFile(std::string fileRoute, std::vector<dataSimulation>&
    dataSimulations) {

  std::ifstream file(fileRoute);

  // Checks if the input is correct. Otherwise it prints out the
  // error message.
  if (!file) {
      std::cerr << "ERROR: Could not open file." << std::endl;
      return EXIT_FAILURE;
  }

  // Continuously take out information from the file until all
  // lines are read
  size_t divider = fileRoute.rfind("/");
  std::string line;
  while (std::getline(file, line)) {
    dataSimulation data;
    data.directory = fileRoute.substr(0, divider + 1);
    // Save the simulation information in a dataSimulation vector
    if (readTxtLine(data, line) == true) {
      dataSimulations.push_back(data);
    }
  }

  return EXIT_SUCCESS;
}

bool readTxtLine(dataSimulation &dataSimulation, const std::string &line) {
  // Used to treat a string as a cin
  std::istringstream ss(line);
  std::vector<std::string> spaces;

  // Divide the line into spaces
  std::string space;
  // Extracts from ss and places it into space, like
  // reading from std.
  while (ss >> space) {
    spaces.push_back(space);
  }

  // Checks that there are exactly 5 spaces.
  // Otherwise print error.
  if (spaces.size() != 5) {
      std::cerr << "ERROR: the line does not contain 5 spaces." << std::endl;
      return false;
  }

  // Save the information into the struct.
  // Pass strings to doubles.
  dataSimulation.route = dataSimulation.directory + spaces[0];
  dataSimulation.binary = spaces[0];
  dataSimulation.time = std::stod(spaces[1]);
  dataSimulation.thermalDiffusivity = std::stod(spaces[2]);
  dataSimulation.dimentions = std::stod(spaces[3]);
  dataSimulation.epsilon = std::stod(spaces[4]);

  return true;
}

int readPlate(dataSimulation& dataSimulation) {
  // Get the route from the struct
  std::string route = dataSimulation.route;
  // Open the binary file
  std::ifstream file(route, std::ios::binary);

  // Check if it was accessed correctly
  if (!file) {
    std::cerr << "ERROR: Could not read the plate " << route << std::endl;
    return EXIT_FAILURE;
  }

  // Read the matrix size from the file
  file.read(reinterpret_cast<char*>(&dataSimulation.rows), sizeof(size_t));
  file.read(reinterpret_cast<char*>(&dataSimulation.columns), sizeof(size_t));

  // Create a temporary dynamic matrix to save the values read
  std::vector<std::vector<double>>* auxMatrix1 =
    new std::vector<std::vector<double>>;

  // Reference to make accessing the temporary matrix easier
  std::vector<std::vector<double>>&  matrizDePaso2 = *auxMatrix1;
  // Resize the matrix based on the read data
  auxMatrix1->resize(dataSimulation.rows);

  // Read the values of the matrix from the file
  for (size_t row = 0; row < dataSimulation.rows; ++row) {
    matrizDePaso2[row].resize(dataSimulation.columns);
    for (size_t column = 0; column < dataSimulation.columns; ++column) {
      file.read(reinterpret_cast<char*>
          (&(matrizDePaso2[row][column])), sizeof(double));
    }
  }

  file.close();

  // Create the plates needed for the simulation
  dataSimulation.futurePlate.resize(dataSimulation.rows,
    std::vector<double>(dataSimulation.columns));
  dataSimulation.pastPlate.resize(dataSimulation.rows,
    std::vector<double>(dataSimulation.columns));

  // Transfer the values from the temp matrix to the simulation ones
  for (size_t row = 0; row < dataSimulation.rows; ++row) {
    for (size_t column = 0; column < dataSimulation.columns; ++column) {
      dataSimulation.futurePlate[row][column] = matrizDePaso2[row][column];
      dataSimulation.pastPlate[row][column] = matrizDePaso2[row][column];
    }
  }
  // Free memory
  delete auxMatrix1;

  return EXIT_SUCCESS;
}
