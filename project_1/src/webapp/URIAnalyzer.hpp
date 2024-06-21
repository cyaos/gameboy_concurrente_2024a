// Copyright 2024 GameBoy

#ifndef URIANALYSER_HPP
#define URIANALYSER_HPP

#include <vector>

#include "Assembler.hpp"
#include "Structs.hpp"

class URIAnalyzer : public Assembler<HttpPackage_t, Element_t> {
 public:

  URIAnalyzer();

  ~URIAnalyzer();

  int run() override;

  void consume(HttpPackage httpPackage) override;

  void setID(int64_t newID);
  int64_t getID();
};

#endif
