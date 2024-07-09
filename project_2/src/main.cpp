// Copyright 2024 GameBoy

#include <mpi.h>

#include "HeatSimulation.hpp"
// PROGRAM ARGUMENTS:
// - argv[0] = program name
// - argv[1] = job path / input file
/**
 * @brief Checks the command-line arguments and sets the number of threads and processes.
 * @param argc argument count.
 * @param argv the arguments.
 * @param total_threads variable that will store the total number of threads.
 * @param total_processes variable that will store the total number of processes.
 */
void checkArguments(int argc, char* argv[],
                    size_t& total_threads, int& total_processes);

/**
 * @brief main that initializes MPI, reads simulation data from a file, distributes work among processes, 
 * performs the simulations, and generates a report.
 * 
 * @param argc argument count.
 * @param argv array containing the arguments.
 * @return error code
 */
int main(int argc, char* argv[]) {
  size_t total_threads = 0;
  int total_processes = 0;

  checkArguments(argc, argv, total_threads, total_processes);

  std::cout << "Total threads " << total_threads << "\n";  // TEST
  omp_set_num_threads(total_threads);

  if (MPI_Init(&argc, &argv) != MPI_SUCCESS) {
    std::cerr << "ERROR: Could not start MPI processes.\n";
    return EXIT_FAILURE;
  }

  // Start timer
  double start_time = omp_get_wtime();
  // Create a vector of simulation data
  std::vector<simulationData_t> dataSimulations;
  // Read the .txt file and save the information into the struct
  readFile(argv[1], dataSimulations);

  // Create the attributes to save which work each process should do.
  // The absolute start of the vector
  int start = 0;
  // The end of the vector which is it's size
  int end = dataSimulations.size();

  // Set the process number/count
  int process_count = -1;
  MPI_Comm_size(MPI_COMM_WORLD, &process_count);
  int process_number = -1;
  MPI_Comm_rank(MPI_COMM_WORLD, &process_number);

  // Call a function to define the start and end index to the current process
  int start_index = calculateStart(process_number, end, process_count,
  start);
  int end_index = calculateEnd(process_number, end, process_count, start);

  // Start up the simulations
  // Dividing the simulations into threads
  #pragma omp parallel for schedule(dynamic) num_threads(total_threads) \
    default(none) shared(dataSimulations, start_index, end_index)
  for (int simulacion_index = start_index; simulacion_index <
  end_index; simulacion_index++) {
    // Preparar la simulación
    prepareSimulation(dataSimulations[simulacion_index]);
  }

  // Manage results depending on the current process
  int error = EXIT_SUCCESS;
  if (process_number == 0) {
    // Rank 0 recieves all the information
    if (recieveData(dataSimulations) == EXIT_FAILURE) {
      error = EXIT_FAILURE;
    }
    // Save ending time of the simulations
    double end_time = omp_get_wtime();
    double time = end_time - start_time;
    // Generate tsv report
    generateReport(dataSimulations);
    // Print out total time
    printf("duracion: %.4lfs\n", time);
  } else {
    // The rest of the processes should send the information to
    // process 0
    for (int simulation_index = start_index; simulation_index <
    end_index; ++simulation_index) {
      if (MPI_Send(&dataSimulations[simulation_index].state, 1,
      MPI_UINT64_T, 0, 0, MPI_COMM_WORLD) != MPI_SUCCESS) {
        std::cerr << "ERROR: Could not send data.\n";
        error = EXIT_FAILURE;
      }
    }
  }

  // Sync all processes
  MPI_Barrier(MPI_COMM_WORLD);
  // Finish MPI
  MPI_Finalize();

  return error;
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

/**
 * @brief Prints the details of each simulation data entry.
 * @param dataSimulations vector that contains the data.
 */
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
