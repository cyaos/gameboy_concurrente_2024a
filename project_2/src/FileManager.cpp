// Copyright [2024] Gameboy

#include "FileManager.hpp"

FileManager::FileManager() {}

FileManager::~FileManager() {}

bool FileManager::openFile(const char * fileName, int mode) {}

bool FileManager::closeFile() {}

bool FileManager::fileExists(const char * fileName) {}

void FileManager::splitString(std::string line, char divider,
    std::vector<std::string> & splitArray) {}

double FileManager::readBinaryDouble() {}

size_t FileManager::readBinaryInteger() {}

bool FileManager::isEndOfFile() {}
