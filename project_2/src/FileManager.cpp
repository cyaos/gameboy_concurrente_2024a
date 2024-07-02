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

bool FileManager::fileExists(const char * fileName) {}

void FileManager::splitString(std::string line, char divider,
    std::vector<std::string> & splitArray) {}

double FileManager::readBinaryDouble() {}

size_t FileManager::readBinaryInteger() {}

bool FileManager::isEndOfFile() {}
