// Copyright 2024 GameBoy

#ifndef URIANALYSER_HPP
#define URIANALYSER_HPP

#include <vector>

#include "Assembler.hpp"
#include "Structs.hpp"

class URIAnalyzer : public Assembler<HttpPackage, std::vector<int64_t>> {
 public:
  URIAnalyzer();

  ~URIAnalyzer();

  int run() override;

  void consume(HttpPackage httpPackage) override;
};

#endif
