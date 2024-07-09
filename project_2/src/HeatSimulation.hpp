// Copyright [2024] Gameboy

#ifndef HEATSIMULATION_HPP
#define HEATSIMULATION_HPP

#include <inttypes.h>
#include <omp.h>
#include <mpi.h>
#include <algorithm>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

/// @brief Struct that stores information related to the que heat transfer
/// simulation.
struct simulationData_t {
  /// Total of execution threads the program can use.
  uint64_t totalThreads = 0;

  /// Route to the text file.
  std::string route = "";  // std::string inputPath;

  /// Directory to place the output files.
  std::string directory = "";  // std::string outputPath;

  /// Name of the resulting binary file.
  std::string binary = "";

  /// Coeficient of the thermal diffusivity (a).
  double thermalDiffusivity = 0;

  /// Number of rows on the plate (R).
  size_t totalRows = 0;

  /// Number of columns on the plate (C).
  size_t totalColumns = 0;

  /// Dimentions of the plate.
  double dimentions = 0;

  /// Total time of the simulation (Δt).
  double time = 0;

  /// Epsilon value to determine the thermal equilibrium (ε).
  double epsilon = 0;

  /// Current state of the simulation (k).
  size_t state = 0;

  /// Matrix that represents the past state of the plate.
  std::vector<std::vector<double>> pastPlate;

  /// Matrix that represents the future state of the plate.
  std::vector<std::vector<double>> futurePlate;
};

// Functions:

/// @brief Check if the program arguments are correct or not.
/// @param argc Total of arguments.
/// @param argv Array of arguments.
void checkArguments(int argc, char* argv[], size_t& total_threads);

/// @brief Print all the members of all the dataSimulation structs. It is used
/// to check if the program is reading the input files correctly.
/// @param dataSimulation Vector that contains all the data simulations.
void printDataSimulations(std::vector<simulationData_t> dataSimulations);

/// @brief Recieves the process information
/// @param simulationData The vector of simulation information
/// @return EXIT_SUCCESS if it is successful
int recieveData(std::vector<simulationData_t>& simulationData);

/// @brief Checks to see if the plate is read correctly
/// before running the simulation
/// @param simulationData The simulationData to be processed
/// @return EXIT_SUCCESS if it is done correctly
int prepareSimulation(simulationData_t& simulationData);

/// @brief Runs the simulation, makes sure everything is
/// equilibrated before returning.
/// @param simulationData The simulation data to be managed.
void runSimulation(simulationData_t& simulationData);

/// @brief Updates the future plate's temperature
/// @param simulationData The simulation data to be processed.
void updatePlate(simulationData_t& simulationData);

// Updates the cell of the future plate provided
void updateCell(size_t row, size_t column, simulationData_t& simulationData);

/// @brief Calculates the future temperature of the current cell
/// @param adjacentCellSum The sum of the adjacent cells to the current
/// @param currentPlate The value of the current cell
/// @param simulationData The simulation data to be managed
/// @return The future temperature of the cell
double calculateTemp(double adjacentCellSum, double currentPlate,
                     simulationData_t& simulationData);

/// @brief Temporary method to check the values of the plate
/// by using prints.
/// @param plate The plate to be checked.
void checkPlateState(std::vector<std::vector<double>>& plate);

/// @brief Formats the time into YYYY/MM/DD hh:mm:ss.
/// @param seconds The elapsed time to be converted.
/// @return A string in the YYYY/MM/DD hh:mm:ss format.
std::string elapsedTime(const time_t seconds);

/// @brief writes the final plate into a binary file
/// @param simulationData the struct containging the information
/// @return success or fail
int writeToBin(simulationData_t& simulationData);

/// @brief Creates an output file, then adds the contents
/// of the simulation data vector into the file.
/// @param simulationData the vector to be read and added onto
/// the file.
/// @return EXIT_SUCCESS if the file is created properly.
int generateReport(std::vector<simulationData_t>& simulationData);

/// @brief It reads the simulation information from a txt file.
/// and then saves the information in a vector of dataSimulations.
/// @param fileRoute The route to the file that contains the information.
/// @param dataSimulations Reference to the vector to which the structs will
/// be contained.
void readFile(const std::string fileRoute,
              std::vector<simulationData_t>& dataSimulations);

/// @brief Reads a line of the text file and it obtains the data of the
/// simulation object.
/// @param dataSimulation Reference to the struct that contains the data.
/// @param line The line that will be read.
/// @return True if the line is read correctly and dataSimulation gets all the
/// data needed.
bool readTextLine(simulationData_t& simulationData, const std::string& line);

/// @brief Reads the values from a binary file and saves the information
/// in the struct.
/// @param dataSimulation Rerefence to the struct.
/// @return EXIT_SUCCESS if the values were read and saved correctly.
int readPlate(simulationData_t& simulationData);

/// @brief Checks if the temperature is equilibrated.
/// @param simulationData The data to be handled
/// @return True if it is equilibrated.
bool checkEquilibration(simulationData_t& simulationData);

/// @brief Copies the future plate onto the past plate.
/// @param simulationData The data to be handled.
void overWrite(simulationData_t& simulationData);

/// @brief Calulates which simulation the current process
/// should start with.
/// @param rank The process rank number
/// @param end The end of the vector
/// @param workers The amount of workers
/// @param begin The start of the vector
/// @return The index to which the process should start handling
int calculateStart(int rank, int end, int workers, int begin);

/// @brief Calulates which simulation the current process
/// should end with.
/// @param rank The process rank number
/// @param end The end of the vector
/// @param workers The amount of workers
/// @param begin The start of the vector
/// @return The index to which the process should end handling with
int calculateEnd(int rank, int end, int workers, int begin);

#endif  // HEATSIMULATION_HPP
