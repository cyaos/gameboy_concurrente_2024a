// Copyright 2024 GameBoy

#include "HeatSimulation.hpp"

// PROGRAM ARGUMENTS:
// - argv[0] = program name
// - argv[1] = job path / input file
// - argv[2] = total threads

int main(int argc, char* argv[]) {
  size_t total_threads = 0;

  checkArguments(argc, argv, total_threads);

  std::cout << "Total threads " << total_threads << "\n";  // TEST

  std::vector<simulationData_t> dataSimulations;

  readFile(argv[1], dataSimulations);

  printDataSimulations(dataSimulations);  // TEST
  prepareSimulation(dataSimulations[1]);  // Temporary, only tests one
  // The loop in run simulation has to be fixed before implementing this
  // for (size_t index = 0; index < dataSimulations.size(); index++) {
  //   prepareSimulation(dataSimulations[index]);
  // }

  return EXIT_SUCCESS;
}

void checkArguments(int argc, char* argv[], size_t &total_threads) {
  if (argc < 2) {
    std::cerr << "USE: " << argv[0] << "/[name-of-file.txt]\n";
    exit(EXIT_FAILURE);
  }

  if (argc == 3) {
    std::cout << "Using argv[2] " << argv[2] << " as total_threads.\n";
    total_threads = std::stoll(argv[2]);
  } else {
    std::cout << "Using current CPU cores available as total_threads.\n";
    total_threads = std::thread::hardware_concurrency();
  }
}

void printDataSimulations(std::vector<simulationData_t> dataSimulations) {
  // USED TO CHECK IF IT IS READING THE TXT FILES CORRECTLY
  // To test, enter ./bin/project_2 ./tests/job001/job001.txt
  for (size_t i = 0; i < dataSimulations.size(); i++) {
    std::cout << "LINE " << i << ": ";
    std::cout << dataSimulations[i].route << " ";
    std::cout << dataSimulations[i].directory << " ";
    std::cout << dataSimulations[i].binary << " ";
    std::cout << dataSimulations[i].time << " ";
    std::cout << dataSimulations[i].thermalDiffusivity << " ";
    std::cout << dataSimulations[i].dimentions << " ";
    std::cout << dataSimulations[i].epsilon << "\n";
  }
}

