// Copyright [2024] Gameboy

#include <omp.h>

#include <cmath>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "HeatSimulation.hpp"

void readFile(const std::string fileRoute,
              std::vector<simulationData_t>& dataSimulations) {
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

bool readTextLine(simulationData_t& simulationData, const std::string& line) {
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
  file.read(reinterpret_cast<char*>(&simulationData.totalRows), sizeof(size_t));

  file.read(reinterpret_cast<char*>(&simulationData.totalColumns),
            sizeof(size_t));

  // Create a temporary dynamic matrix to save the values read:
  std::vector<std::vector<double>>* auxMatrix1 =
      new std::vector<std::vector<double>>;

  // Reference to make accessing the temporary matrix easier:
  std::vector<std::vector<double>>& matrizDePaso2 = *auxMatrix1;

  // Resize the matrix based on the read data:
  auxMatrix1->resize(simulationData.totalRows);

  // Read the values of the matrix from the file:
  for (size_t row = 0; row < simulationData.totalRows; ++row) {
    matrizDePaso2[row].resize(simulationData.totalColumns);

    for (size_t column = 0; column < simulationData.totalColumns; ++column) {
      file.read(reinterpret_cast<char*>(&(matrizDePaso2[row][column])),
                sizeof(double));
    }
  }

  file.close();

  // Create the plates needed for the simulation:
  simulationData.futurePlate.resize(
      simulationData.totalRows,
      std::vector<double>(simulationData.totalColumns));

  simulationData.pastPlate.resize(
      simulationData.totalRows,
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

int writeToBin(simulationData_t& simulationData) {
  // writes the final state of the simulation into a plate file
  std::string filename = simulationData.binary;
  std::string finalK = std::to_string(simulationData.state);
  std::string toInsert = "-" + finalK;  // the -k
  size_t insertPos =
      filename.find_last_of('.');  // finds the index of the . before the bin
  if (insertPos != std::string::npos) {
    filename.insert(insertPos, toInsert);
  }
  std::string route = simulationData.directory + "/" + filename;
  std::ofstream outputFile(route, std::ios::binary);

  if (!outputFile) {
    std::cerr << "ERROR: Output file error.\n";
    return EXIT_FAILURE;
  }

  // memcpy the rows and the columns
  char rowBuf[8];
  char colBuf[8];

  uint64_t totalRows = simulationData.totalRows;
  uint64_t totalCols = simulationData.totalColumns;
  std::memcpy(rowBuf, &simulationData.totalRows,
              sizeof(simulationData.totalRows));
  std::memcpy(colBuf, &simulationData.totalColumns,
              sizeof(simulationData.totalRows));

  outputFile.write(rowBuf, 8);
  outputFile.write(colBuf, 8);

  // memcpy the matrix
  double matrix[totalRows][totalCols];

  // copy vector into matrix
  for (uint64_t i = 0; i < totalRows; ++i) {
    for (uint64_t j = 0; j < totalCols; ++j) {
      matrix[i][j] = simulationData.pastPlate[i][j];
    }
  }

  uint64_t matrixSize = (totalRows * totalCols * sizeof(double));

  char* matrixBuf = new char[matrixSize];
  std::memcpy(matrixBuf, matrix, totalRows * totalCols * sizeof(double));

  outputFile.write(matrixBuf, (totalRows * totalCols * sizeof(double)));

  outputFile.close();

  delete[] matrixBuf;

  return EXIT_SUCCESS;
}

int generateReport(std::vector<simulationData_t>& simulationData) {
  // Creates a file where the output information will be stored
  // It will be created in the same directory as the input.txt
  // the filename is the same as the directory name + .tsv
  std::string filename = simulationData[0].directory;
  std::cout << filename << std::endl;
  // we remove the slash after the name of the directory
  size_t index = filename.find_last_of("/");
  if (index == filename.size() - 1) {
    filename.erase(index);
  }

  // we remove everything before the slash before the name of the dir
  index = filename.find_last_of("/");
  if (index != std::string::npos) {
    filename.erase(0, index);
  }

  filename += ".tsv";
  std::cout << filename << std::endl;

  std::string outputDir = simulationData[0].directory;
  index = outputDir.find_last_of("/");
  if (index == outputDir.size() - 1) {
    outputDir.erase(index);
  }

  outputDir += filename;

  std::cout << outputDir << std::endl;
  // std::string route = simulationData[0].directory + "/output.txt";
  std::ofstream outputFile(outputDir, std::ios::trunc);

  // // Iterating through the struct vector, it adds the data to the file
  for (size_t index = 0; index < simulationData.size(); index++) {
    double totalTime = simulationData[index].state * simulationData[index].time;
    // std::string route = simulationData[0].directory;
    // Checks to see if the file was opened/created correctly:
    if (!outputFile) {
      std::cerr << "ERROR: Output file error.\n";
      return EXIT_FAILURE;
    }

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

  std::cout << "An output file has been generated in: "
            << simulationData[0].directory << "\n";

  return EXIT_SUCCESS;
}

std::string elapsedTime(const time_t seconds) {
  // Made taking into consideration it should all fit into YYYY/MM/DD hh:mm:ss
  char elapsedTime[48];

  // Convert the time:
  const std::tm& gmt = *std::gmtime(&seconds);
  snprintf(elapsedTime, sizeof elapsedTime, "%04d/%02d/%02d\t%02d:%02d:%02d",
           gmt.tm_year - 70, gmt.tm_mon, gmt.tm_mday - 1, gmt.tm_hour,
           gmt.tm_min, gmt.tm_sec);

  // Return the string of the formatted time:
  return elapsedTime;
}

int prepareSimulation(simulationData_t& simulationData) {
  // The matrices are initialized with the dimentions.
  // The dimentions are already initialized within the struct with a value of 0.
  simulationData.futurePlate.resize(
      simulationData.totalRows,
      std::vector<double>(simulationData.totalColumns));
  simulationData.pastPlate.resize(
      simulationData.totalRows,
      std::vector<double>(simulationData.totalColumns));

  // Makes sure the plate file is accessible before the simulation takes place:
  if (!(readPlate(simulationData) == EXIT_SUCCESS)) {
    std::cerr << "ERROR: Something went wrong while reading the"
              << " binary file\n";
    return EXIT_FAILURE;
  } else {
    runSimulation(simulationData);
    writeToBin(simulationData);
  }

  return EXIT_SUCCESS;
}

void runSimulation(simulationData_t& simulationData) {
  bool equilibrated = false;
  while (!equilibrated) {
    simulationData.state++;

    // Passes the plate to the next state:
    updatePlate(simulationData);

    if (!checkEquilibration(simulationData)) {
      overWrite(simulationData);
    } else {
      equilibrated = true;
    }
  }
}

bool checkEquilibration(simulationData_t& simulationData) {
  double epsilon = simulationData.epsilon;
  bool equilibrated = true;
  size_t rows = simulationData.totalRows;
  size_t columns = simulationData.totalColumns;

  #pragma omp parallel for schedule(dynamic)
  for (size_t i = 0; i < rows * columns; i++) {
    size_t row = i / columns;
    size_t column = i % columns;

    if (row > 0 && row < rows - 1 && column > 0 && column < columns - 1
    && std::abs(simulationData.futurePlate[row][column] -
    simulationData.pastPlate[row][column]) > epsilon) {
      #pragma omp critical
      equilibrated = false;
    }
  }
  return equilibrated;
}

void overWrite(simulationData_t& simulationData) {
  size_t rows = simulationData.totalRows;
  size_t columns = simulationData.totalColumns;

  #pragma omp parallel for schedule(dynamic)
  for (size_t i = 0; i < rows * columns; i++) {
    size_t row = i / columns;
    size_t column = i % columns;

    if (row > 0 && row < rows - 1 && column > 0 && column < columns - 1) {
      simulationData.pastPlate[row][column] =
        simulationData.futurePlate[row][column];
    }
  }
}

void checkPlateState(std::vector<std::vector<double>>& plate) {
  for (size_t row = 0; row < plate.size(); row++) {
    for (size_t column = 0; column < plate[row].size(); column++) {
      std::cout << plate[row][column] << " ";
    }

    std::cout << "\n";
  }
}

void updatePlate(simulationData_t& simulationData) {
  size_t rows = simulationData.totalRows;
  size_t columns = simulationData.totalColumns;

  #pragma omp parallel for schedule(dynamic)
  for (size_t i = 0; i < rows * columns; i++) {
    size_t row = i / columns;
    size_t column = i % columns;

    if (row > 0 && row < rows - 1 && column > 0 && column < columns - 1) {
      updateCell(row, column, simulationData);
    }
  }
}

void updateCell(size_t row, size_t column, simulationData_t& simulationData) {
  // Add up the contents of the adjacent cells of the pastPlate[row][column]
  // given through the parameters. Up, down, left, and right.
  double adjacentCellSum = simulationData.pastPlate[row - 1][column] +
                           simulationData.pastPlate[row][column + 1] +
                           simulationData.pastPlate[row + 1][column] +
                           simulationData.pastPlate[row][column - 1];

  // Calls calculate temp to get the next temperature.
  double nextTemperature = calculateTemp(
      adjacentCellSum, simulationData.pastPlate[row][column], simulationData);

  // Save the new temperature into the future plate.
  simulationData.futurePlate[row][column] = nextTemperature;
}

double calculateTemp(double adjacentCellSum, double currentPlate,
                     simulationData_t& simulationData) {
  // Calculate the energy lost per cel. The 4 is based on the amount of cell
  // interactions. Up, down, left and right.
  double lostEnergy = 4 * currentPlate;

  // Calculates a factor that influences the rate of heat diffusion,
  // based on the simulation's time step, thermal diffusivity,
  // and the grid dimensions.
  double factor = static_cast<double>((simulationData.time *
                                       simulationData.thermalDiffusivity)) /
                  static_cast<double>(simulationData.dimentions *
                                      simulationData.dimentions);
  // Calculate the next temperature based on the calculations done before.
  // pastPlate[][] + factor * (adjCelSum - lostEnergy).
  double nextTemperature =
      currentPlate + factor * (adjacentCellSum - lostEnergy);

  return nextTemperature;
}

int recieveData(std::vector<simulationData_t>& simulationData) {
  int start = 0, end = simulationData.size();
  int error = EXIT_SUCCESS;

  // Obtain total number of processes
  int process_count = -1;
  MPI_Comm_size(MPI_COMM_WORLD, &process_count);

  // Start and end to distribute simulations
  int start_index = -1, end_index = -1;

  // Procesos MPI
  for (int source = 1; source < process_count; ++source) {
    // Calculate the start and end index of every process
    start_index = calculateStart(source, end, process_count, start);
    end_index = calculateEnd(source, end, process_count, start);

    for (int simulation_index = start_index; simulation_index < end_index;
    ++simulation_index) {
      // Recieve the data of every process
      if (MPI_Recv(&simulationData[simulation_index].state, 1, MPI_UINT64_T,
        source, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE) != MPI_SUCCESS) {
        std::cerr << "ERROR: Could not recieve data correctly.\n";
        error = EXIT_FAILURE;
      }
    }
  }
  return error;
}

int calculateStart(int rank, int end, int workers, int begin) {
  // Calculate total range to distribute the simulations
  const int range = end - begin;
  // Return the start index of the current process
  return begin + rank * (range / workers) + std::min(rank, range % workers);
}

int calculateEnd(int rank, int end, int workers, int begin) {
  // Calculates the start to return the start of the next process
  return calculateStart(rank + 1, end, workers, begin);
}
