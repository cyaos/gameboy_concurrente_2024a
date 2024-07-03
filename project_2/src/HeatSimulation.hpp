// Copyright [2024] Gameboy

#ifndef HEATSIMULATION_HPP
#define HEATSIMULATION_HPP

#include <inttypes.h>
#include <string>
#include <vector>

/// @brief Struct that holds onto information related to the que
/// heat simulation
struct dataSimulation {
  /// Route to the text file.
  std::string route;
  /// Directory to place the output files.
  std::string directory;
  /// Name of the resulting biinary file.
  std::string binary;
  /// Coeficient of the thernaml diffusivity.
  double thermalDiffusivity = 0;
  /// Number of rows on the plate.
  size_t rows = 0;
  /// Number of columns on the plate.
  size_t columns = 0;
  /// Dimentions of the plate.
  double dimentions = 0;
  /// Total time of the simulation.
  double time = 0;
  /// Epsilon value to determine the thermal equilibrium.
  double epsilon = 0;
  /// Current state of the simulation.
  size_t state = 0;
  /// Matrix that represents the past state of the plate.
  std::vector<std::vector<double>> pastPlate;
  /// Matrix that represents the future state of the plate.
  std::vector<std::vector<double>> futurePlate;
};

int readFile(const std::string fileRoute,
    std::vector<dataSimulation>& dataSimulations);

bool readTxtLine(dataSimulation& dataSimulation, const std::string& linea);

#endif  // HEATSIMULATION_HPP
