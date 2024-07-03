// Copyright [2024] Gameboy

#include "FileManager.hpp"

FileManager::FileManager() {}

FileManager::~FileManager() {}

bool FileManager::openFile(const char * fileName, int mode) {
  bool openFile = false;
  // if mode = 1, read binary
  // if mode = 0, read txt
  if (mode == 1) {
    fileStream.open(fileName, std::fstream::in | std::fstream::binary);
  } else {
    fileStream.open(fileName, std::fstream::in);
  }
  // Updates the boolean to check if the file was opened correctly
  openFile = fileStream.is_open();
  // If it was not opened correctly, print error.
  if (!openFile) {
    std::cerr << "ERROR: File could not be opened.\n";
  }
  return openFile;
}

bool FileManager::closeFile() {
  // Attempt to close the current file
  fileStream.close();
  // Check if the file is open
  bool fileOpen = fileStream.is_open();
  // if the file is open, print error
  if (fileOpen) {
    std::cerr << "ERROR: The file could not be closed\n";
  }
  // Return the opposite.
  // is open = false because it was not closed
  // not open = true because it was closed
  return !fileOpen;
}

bool FileManager::fileExists(const char * fileName) {
  // temporary fstream to check the existence of the file
  std::fstream aux;
  // Attempt to open the file
  aux.open(fileName, std::fstream::in);
  // Change boolean depending of whether it exists or not
  bool exists = aux.is_open();
  // Close the file before returning
  aux.close();
  return exists;
}

void FileManager::splitString(std::string line, char divider,
  std::vector<std::string> & splitArray) {
  // Temporary string to hold onto characters before/after the divider
  std::string temporary;

  // Iterates through the whole line
  for (size_t index = 0; index < line.size(); ++index) {
    // Saves the characters if they are not the divider
    if (line[index] != divider) {
      temporary += line[index];
    // If it is the divider, it pushes the temporary string into the vector
    } else {
      if (!temporary.empty()) {
        splitArray.push_back(temporary);
      }
      // Clears the string for the following set of characters
      temporary.clear();
    }
  }
  // Push the final set of characters if the temporary string
  // is not empty
  if (!temporary.empty()) {
    splitArray.push_back(temporary);
  }
}

double FileManager::readBinaryDouble() {
  // Double to send back the result
  double binDouble = 0;
  // Checks if the file stream is currently open
  if (fileStream.is_open()) {
    // It saves the double in binDouble
    fileStream.read(reinterpret_cast<char*>(&binDouble), 8);
  } else {
    // If it is not open, an error message is sent
    std::cerr << "ERROR: File not found" << std::endl;
  }
  return binDouble;
}

size_t FileManager::readBinaryInteger() {
  // size_t to send back the result
  size_t binInteger = 0;
  // Checks if the file stream is currently open
  if (fileStream.is_open()) {
    // It saves the size_t in binInteger
    fileStream.read(reinterpret_cast<char*>(&binInteger), 8);
  } else {
    // If it is not open, an error message is sent
    std::cerr << "ERROR: File not found" << std::endl;
  }
  return binInteger;
}

bool FileManager::isEndOfFile() {
  // Revisa utilizando el llamado a EOF
  bool isEOF = fileStream.eof();
  return isEOF;
}
