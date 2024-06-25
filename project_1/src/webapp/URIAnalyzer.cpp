// Copyright 2024 GameBoy

#include <regex>
#include <string>

#include "URIAnalyzer.hpp"

URIAnalyzer::URIAnalyzer() {}

URIAnalyzer::~URIAnalyzer() {}

int URIAnalyzer::run() {
    this -> consumeForever();
  return EXIT_SUCCESS;
}

void URIAnalyzer::consume(HttpPackage httpPackage) {

  std::vector<int64_t> numberVec;
  std::string uri = httpPackage.httpRequest.getURI();
  std::regex numberRegex("-?\\d+(?:\\.\\d+)?");

  // Searches for all the matches:
  std::sregex_iterator it(uri.begin(), uri.end(), numberRegex);
  std::sregex_iterator end;

  // Goes over all the matches and store them in a vector:
  for (; it != end; ++it) {
    std::string matchStr = it -> str();
    int64_t number = std::stoll(matchStr);
    numberVec.push_back(number);
  }

  for (size_t i = 0; i < numberVec.size(); i++) {
    Element_t element(httpPackage.id, numberVec[i], i, numberVec.size());
    produce(element);
  }
}
