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

/// @brief It reads the simulation information from a txt file.
/// and then saves the information in a vector of dataSimulations.
/// @param fileRoute The route to the file that contains the information.
/// @param dataSimulations Reference to the vector to which the structs will be
/// contained.
/// @return EXIT_SUCCESS if it is done correctly and no errors arise
int readFile(const std::string fileRoute,
    std::vector<dataSimulation>& dataSimulations);

/// @brief Reads a line of the text file and it obtains the data
/// of the simulation object
/// @param dataSimulation Reference to the struct that contains the data.
/// @param line The line that will be read.
/// @return True if the line is read correctly and dataSimulation gets
/// all the data needed.
bool readTxtLine(dataSimulation& dataSimulation, const std::string& line);

/// @brief Reads the values from a binary file and saves the information
/// in the struct
/// @param dataSimulation Rerefence to the struct
/// @return EXIT_SUCCESS if the values were read and saved correctly
int readPlate(dataSimulation& dataSimulation);

#endif  // HEATSIMULATION_HPP
