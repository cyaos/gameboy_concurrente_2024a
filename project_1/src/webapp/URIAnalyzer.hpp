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

  /// @brief extracts numbers from this package and sends 
  /// them to the models.
  /// @param httpPackage the package that contains the URI from 
  /// which numbers are extracted
  void consume(HttpPackage httpPackage) override;

};

#endif
