// Copyright 2024 GameBoy

#include <mpi.h>

#include "HeatSimulation.hpp"
// PROGRAM ARGUMENTS:
// - argv[0] = program name
// - argv[1] = job path / input file
// - argv[2] = total threads
void checkArguments(int argc, char* argv[], size_t& total_threads,
                    int& total_processes);
int determineLowest(uint64_t workload[], int total_processes);

int main(int argc, char* argv[]) {
  int size_t total_threads = 0;

  if (MPI_init(&argc, &argv) == MPI_SUCCESS) {
    int total_processes = 0;

    checkArguments(argc, argv, total_threads, total_processes);

    std::cout << "Total threads " << total_threads << "\n";  // TEST
    omp_set_num_threads(total_threads);

    std::vector<simulationData_t> dataSimulations;

    // printDataSimulations(dataSimulations);  // TEST

    int process_number = -1;
    MPI_Comm_rank(MPI_COMM_WORLD, &process_number);

    int process_count = -1;
    MPI_Comm_size(MPI_COMM_WORLD, &process_count);
    if (total_processes == -1 || total_processes > process_count) {
      total_processes = process_count;
    }
    std::cout << "Total processes " << total_processes << "\n";  // TEST

    char process_hostname[MPI_MAX_PROCESSOR_NAME] = {'\0'};
    int hostname_length = -1;
    MPI_Get_processor_name(process_hostname, &hostname_length);

    if (process_number == 0) {
      readFile(argv[1], dataSimulations);

      if (process_count == 1) {
        double start = omp_get_wtime();
        for (size_t index = 0; index < dataSimulations.size(); index++) {
          prepareSimulation(dataSimulations[index]);
        }
        double end = omp_get_wtime();
        double time = end - start;
        generateReport(dataSimulations);
        printf("duracion: %.4lfs\n", time);
      } else {
        uint64_t current_index = 0;
        uint64_t workload[total_processes] = {0};  // we only use chosen amount

        while (current_index < dataSimulations.size()) {
          // we find the process that has the lowest workload assigned
          int dest_process_num = determineLowest(workload, total_processes);
          // edit the workload
          workload[dest_process_num] +=
              (dataSimulations[current_index].totalColumns *
               dataSimulations[current_index].totalRows);

          // Send datasimulation
          MPI_Send(&dataSimulations[current_index],
                   sizeof(dataSimulations[current_index]), MPI_BYTE,
                   dest_process_num, 0, MPI_COMM_WORLD);
          current_index += 1;
        }
        simulationData_t nullData;
        nullData.totalRows = 0;
        // we send it to ALL processes
        for (int i = 1; i < process_count; ++i) {
          MPI_Send(&nullData, sizeof(nullData), MPI_BYTE, i, 0, MPI_COMM_WORLD);
        }
        MPI_Barrier(MPI_COMM_WORLD);
        generateReport(dataSimulations);
      }
    } else {
      std::vector<simulationData_t> toSimulate;
      simulationData_t data;
      while (true) {
        MPI_Recv(&data, sizeof(simulationData_t), MPI_BYTE, MPI_ANY_SOURCE,
                 MPI_ANY_TAG, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        if (data.totalRows == 0) {
          break;
        }
        toSimulate.push_back(data);
      }
      for (uint64_t i = 0; i < toSimulate.size(); ++i) {
        std::cout << "reached prepare simulation\n";
        prepareSimulation(toSimulate[i]);
      }
      MPI_Barrier(MPI_COMM_WORLD);
    }
    // prepareSimulation(dataSimulations[1]);
    MPI_Finalize();
  } else {
    printf("Could not initialize MPI\n");
  }
  // prepareSimulation(dataSimulations[1]);

  return EXIT_SUCCESS;
}

void checkArguments(int argc, char* argv[], size_t& total_threads,
                    int& total_processes) {
  if (argc < 2) {
    std::cerr << "USE: " << argv[0] << "/[name-of-file.txt]\n";
    exit(EXIT_FAILURE);
  }
  if (argc == 3) {
    std::cout << "Using argv[2] " << argv[2] << " as total_threads.\n";
    total_threads = std::stoll(argv[2]);
    std::cout << "Using current CPUs available as number of processes.\n";
    total_processes = -1;
  } else if (argc == 4) {
    std::cout << "Using argv[2] " << argv[2] << " as total_threads.\n";
    total_threads = std::stoll(argv[2]);
    std::cout << "Using argv[3] " << argv[3] << " as number of processes.\n";
    total_processes = std::stoll(argv[3]);

  } else {
    std::cout << "Using current CPU cores available as total_threads.\n";
    total_threads = std::thread::hardware_concurrency();
    std::cout << "Using current CPUs available as number of processes.\n";
    total_processes = -1;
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

int determineLowest(uint64_t workload[], int total_processes) {
  int min_index = 0;
  uint64_t min = workload[0];

  for (int i = 1; i < total_processes; ++i) {
    if (workload[i] < min) {
      min = workload[i];
      min_index = i;
    }
  }

  return min_index;
}
