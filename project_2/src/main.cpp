// Copyright 2024 GameBoy

#include <iostream>
#include "HeatSimulation.hpp"

int main(int argc, char* argv[]) {
  // Checks to see if the correct amount of arguments are sent
  if (argc != 2) {
    std::cerr << "USE: " << argv[0] << "/[name-of-file.txt]" << std::endl;
    return EXIT_FAILURE;
  }

  std::vector<dataSimulation> dataSimulations;
  readFile(argv[1], dataSimulations);

  // USED TO CHECK IF IT IS READING THE TXT FILES CORRECTLY
  // To test, enter ./bin/project_2 ./tests/job001/job001.txt
  // for (size_t i = 0; i < dataSimulations.size(); i ++) {
  //   std::cout << "LINE " << i << std::endl;
  //   std::cout << dataSimulations[i].route << " ";
  //   std::cout << dataSimulations[i].directory << " ";
  //   std::cout << dataSimulations[i].binary << " ";
  //   std::cout << dataSimulations[i].time << " ";
  //   std::cout << dataSimulations[i].thermalDiffusivity << " ";
  //   std::cout << dataSimulations[i].dimentions << " ";
  //   std::cout << dataSimulations[i].epsilon << std::endl;
  // }


  return 0;
}

