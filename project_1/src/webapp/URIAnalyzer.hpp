// Copyright 2024 GameBoy

#ifndef URIANALYSER_HPP
#define URIANALYSER_HPP

#include <vector>

#include "Assembler.hpp"
#include "Structs.hpp"

class URIAnalyzer : public Assembler<HttpPackage_t, Element_t> {
 private: 
 int64_t id;
 int64_t idGen;
 bool adder;
 public:

  URIAnalyzer();
  URIAnalyzer(int64_t id, int64_t maxConections);

  URIAnalyzer& operator=(const URIAnalyzer& other) {
    if (this != &other) { // Evita la auto-asignación
      this->id = other.id;
      this->idGen = other.idGen;
      this->adder = other.adder;
    }
    return *this;
  }

  ~URIAnalyzer();

  int run() override;

  void consume(HttpPackage httpPackage) override;

  void setID(int64_t newID);
  int64_t getID();
};

#endif
