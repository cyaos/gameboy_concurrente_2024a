// Copyright [2024] Gameboy

#include <cmath>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>

#include "HeatSimulation.hpp"

void readFile(const std::string fileRoute, std::vector<simulationData_t>&
    dataSimulations) {

  std::ifstream file(fileRoute);

  // Checks if the input is correct. Otherwise it prints an error message.
  if (!file) {
      std::cerr << "ERROR: Couldn't open file " << fileRoute << "\n";
      exit(EXIT_FAILURE);
  }

  // Continuously take out information from the file until all lines are read:
  size_t divider = fileRoute.rfind("/");
  std::string line = "";

  while (std::getline(file, line)) {
    simulationData_t newSimulationData;

    newSimulationData.directory =
      (divider != std::string::npos) ? fileRoute.substr(0, divider + 1) : "";

    // Save the simulation information in the dataSimulation vector:
    if (readTextLine(newSimulationData, line) == true) {
      dataSimulations.push_back(newSimulationData);
    }
  }
}

bool readTextLine(simulationData_t& simulationData, const std::string &line) {
  // Used to treat a string as a cin:
  std::istringstream ss(line);
  std::vector<std::string> spaces;

  // Divide the line into spaces:
  std::string space = "";

  // Extracts from ss and places it into space, like reading from std:
  while (ss >> space) {
    spaces.push_back(space);
  }

  // Checks that there are exactly 5 spaces, ttherwise print error:
  if (spaces.size() != 5) {
      std::cerr << "ERROR: the line does not contain 5 spaces.\n";
      return false;
  }

  // Save the information into the struct and cast strings to doubles:
  simulationData.route = simulationData.directory + spaces[0];
  simulationData.binary = spaces[0];
  simulationData.time = std::stod(spaces[1]);
  simulationData.thermalDiffusivity = std::stod(spaces[2]);
  simulationData.dimentions = std::stod(spaces[3]);
  simulationData.epsilon = std::stod(spaces[4]);

  return true;
}

int readPlate(simulationData_t& simulationData) {
  // Get the route from the struct:
  std::string route = simulationData.route;

  // Open the binary file:
  std::ifstream file(route, std::ios::binary);

  // Check if it was accessed correctly:
  if (!file) {
    std::cerr << "ERROR: Couldn't read the plate. " << route << "\n";
    exit(EXIT_FAILURE);
  }

  // Read the matrix size from the file:
  file.read(reinterpret_cast<char*>
    (&simulationData.totalRows), sizeof(size_t));

  file.read(reinterpret_cast<char*>
    (&simulationData.totalColumns), sizeof(size_t));

  // Create a temporary dynamic matrix to save the values read:
  std::vector<std::vector<double>>* auxMatrix1 =
    new std::vector<std::vector<double>>;

  // Reference to make accessing the temporary matrix easier:
  std::vector<std::vector<double>>&  matrizDePaso2 = *auxMatrix1;

  // Resize the matrix based on the read data:
  auxMatrix1 -> resize(simulationData.totalRows);

  // Read the values of the matrix from the file:
  for (size_t row = 0; row < simulationData.totalRows; ++row) {
    matrizDePaso2[row].resize(simulationData.totalColumns);

    for (size_t column = 0; column < simulationData.totalColumns; ++column) {
      file.read(reinterpret_cast<char*>
          (&(matrizDePaso2[row][column])), sizeof(double));
    }
  }

  file.close();

  // Create the plates needed for the simulation:
  simulationData.futurePlate.resize(simulationData.totalRows,
    std::vector<double>(simulationData.totalColumns));

  simulationData.pastPlate.resize(simulationData.totalRows,
    std::vector<double>(simulationData.totalColumns));

  // Transfer the values from the temp matrix to the simulation ones:
  for (size_t row = 0; row < simulationData.totalRows; ++row) {
    for (size_t column = 0; column < simulationData.totalColumns; ++column) {
      simulationData.futurePlate[row][column] = matrizDePaso2[row][column];
      simulationData.pastPlate[row][column] = matrizDePaso2[row][column];
    }
  }

  delete auxMatrix1;  // Free memory.

  return EXIT_SUCCESS;
}

int generateReport(std::vector<simulationData_t>& simulationData) {
  // Creates a file where the output information will be stored
  // It will be created in the same directory as the input.txt
  std::string route = simulationData[0].directory + "/output.txt";
  std::ofstream outputFile(route, std::ios::trunc);

  // Checks to see if the file was opened/created correctly:
  if (!outputFile) {
    std::cerr << "ERROR: Output file error.\n";
    return EXIT_FAILURE;
  }

  // Iterating through the struct vector, it adds the data to the file
  for (size_t index = 0; index < simulationData.size(); index++) {
    double totalTime = simulationData[index].state * simulationData[index].time;

    // The data being added onto the output file:
    outputFile << simulationData[index].binary << "\t";
    outputFile << simulationData[index].time << "\t";
    outputFile << simulationData[index].thermalDiffusivity << "\t";
    outputFile << simulationData[index].dimentions << "\t";
    outputFile << simulationData[index].epsilon << "\t";
    outputFile << simulationData[index].state << "\t";

    // Format the time that has passed:
    outputFile << elapsedTime(static_cast<time_t>(totalTime)) << "\n";
  }

  // Close the file:
  outputFile.close();

  std::cout << "An output file has been generated in: " <<
    simulationData[0].directory << "\n";

  return EXIT_SUCCESS;
}

std::string elapsedTime(const time_t seconds) {
  // Made taking into consideration it should all fit into YYYY/MM/DD hh:mm:ss
  char elapsedTime[48];

  // Convert the time:
  const std::tm& gmt = * std::gmtime(&seconds);
  snprintf(elapsedTime, sizeof(elapsedTime), "%04d/%02d/%02d\t%02d:%02d:%02d",
    gmt.tm_year - 70, gmt.tm_mon, gmt.tm_mday - 1,
    gmt.tm_hour, gmt.tm_min, gmt.tm_sec);

  // Return the string of the formatted time:
  return elapsedTime;
}

int prepareSimulation(simulationData_t& simulationData) {
  // The matrices are initialized with the dimentions.
  // The dimentions are already initialized within the struct
  // with a value of 0
  simulationData.futurePlate.resize(simulationData.totalRows,
    std::vector<double>(simulationData.totalColumns));
  simulationData.pastPlate.resize(simulationData.totalRows,
    std::vector<double>(simulationData.totalColumns));

  // Makes sure the plate file is accessible before the
  // simulation takes place
  if (!(readPlate(simulationData) == EXIT_SUCCESS)) {
    std::cerr << "ERROR: Something went wrong while reading the" <<
      " binary file" <<std::endl;

    return EXIT_FAILURE;
  } else {
    runSimulation(simulationData);
  // Write the obtained results into the plate file
  // updatePlate(simulationData) still to be implemented
  }
  return EXIT_SUCCESS;
}

void runSimulation(simulationData_t& simulationData) {
  (void)simulationData; // Just to stop the tsan warning in the meantime
  std::cout << "This function doesn't do anything yet :sob:" << std::endl;
}
