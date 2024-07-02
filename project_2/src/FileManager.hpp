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

/// @brief Una clase que trabaja con los inputs
/// y outputs de los archivos.
class FileHandler {
 private:
  /// Se utilizara para manejar los archivos.
  /// Ej. fileStream.open(nombreArchivo, modo),
  /// fileStream.eof(), entre otros.
  std::fstream fileStream;

 public:
  bool openFile();
  bool closeFile();
  bool fileExists();
  int readSimulationParams();
  void splitString();
  double readBinaryDouble();
  size_t readBinaryInteger();
  bool isEndOfFile();
};

#endif  // FILEMANAGER_HPP
