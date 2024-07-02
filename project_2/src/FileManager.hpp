// Copyright [2024] Gameboy

#ifndef FILEMANAGER_HPP
#define FILEMANAGER_HPP

#include <stdlib.h>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <vector>
#include <sstream>
#include <bitset>

/// @brief Class that manages the inputs and outputs
/// of files.
class FileManager {
 private:
  /// Will be used to handle files.
  /// ex. fileStream.open(fileName, mode)
  std::fstream fileStream;

 public:
  /// @brief Constructor
  FileManager();

  /// @brief Destructor
  ~FileManager();

  /// @brief Opens the file that was recieved
  /// @param fileName the name of the file to be worked with
  /// @param mode 1 means reading in binary, 0 means reading a txt
  /// @return true if it is done successfully
  bool openFile(const char * fileName, int mode = 0);

  /// @brief Closes the current file
  /// @return true if done properly
  bool closeFile();

  /// @brief Checks if a file exists
  /// @param fileName name of the file to look for
  /// @return true if it exists
  bool fileExists(const char * fileName);

  // TODO(you): Create the simulation class to know which parameters
  // will be taken into account for this method
  // int readSimulationParams();

  /// @brief Splits a string depending on the divider
  /// @param line string to split
  /// @param divider the divider that defines a split
  /// @param splitArray the vector used to store the result
  void splitString(std::string line, char divider,
    std::vector<std::string> & splitArray);

  /// @brief Reads one double from the binary file
  /// @return returns the value
  double readBinaryDouble();

  /// @brief Reads one integer from the binary file
  /// @return returns the value
  size_t readBinaryInteger();

  /// @brief Checks if the end of file has been reached
  /// @return true if it has reached the end
  bool isEndOfFile();
};

#endif  // FILEMANAGER_HPP
