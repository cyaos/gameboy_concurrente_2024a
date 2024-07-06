// Copyright 2024 GameBoy

#include "HeatSimulation.hpp"

// PROGRAM ARGUMENTS:
// - argv[0] = program name
// - argv[1] = job path / input file
// - argv[2] = total threads

int main(int argc, char* argv[]) {
  checkArguments(argc, argv);

  std::vector<simulationData_t> dataSimulations;

  readFile(argv[1], dataSimulations);

  printDataSimulations(dataSimulations);  // TEST

  return EXIT_SUCCESS;
}

void checkArguments(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "USE: " << argv[0] << "/[name-of-file.txt]\n";
    exit(EXIT_FAILURE);
  }
}

void printDataSimulations(std::vector<simulationData_t> dataSimulations) {
  // USED TO CHECK IF IT IS READING THE TXT FILES CORRECTLY
  // To test, enter ./bin/project_2 ./tests/job001/job001.txt
  for (size_t i = 0; i < dataSimulations.size(); i++) {
    std::cout << "LINE " << i << ":\n";
    std::cout << dataSimulations[i].route << " ";
    std::cout << dataSimulations[i].directory << " ";
    std::cout << dataSimulations[i].binary << " ";
    std::cout << dataSimulations[i].time << " ";
    std::cout << dataSimulations[i].thermalDiffusivity << " ";
    std::cout << dataSimulations[i].dimentions << " ";
    std::cout << dataSimulations[i].epsilon << "\n";
  }
}

