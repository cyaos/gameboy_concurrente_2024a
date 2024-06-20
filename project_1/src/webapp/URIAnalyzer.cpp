// Copyright 2024 GameBoy
#include <regex>
#include "URIAnalyzer.hpp"

URIAnalyzer::URIAnalyzer(){

}


URIAnalyzer::URIAnalyzer(int64_t id, int64_t maxConections):
id(id),
idGen(maxConections)
{
  adder = id != 0;
  if(adder){
    idGen = maxConections * 4;
    id = 0;
  } else {
    idGen = maxConections * 2;
  }
}

URIAnalyzer::~URIAnalyzer() {}

int URIAnalyzer::run() {
    this -> consumeForever();
  return EXIT_SUCCESS;
}

void URIAnalyzer::consume(HttpPackage httpPackage) {
  // if (httpPackage.httpRequest.getMethod() == "GET"
  //   && httpPackage.httpRequest.getURI() == "/fact") {
  //   // this -> serveHomepage(httpPackage.httpRequest, httpPackage.httpResponse);
  // }

  // if (httpPackage.httpRequest.getMethod() == "GET"
  //   && httpPackage.httpRequest.getURI() == "/gold") {
  //   // this -> serveHomepage(httpPackage.httpRequest, httpPackage.httpResponse);
  // }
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

  ++id;
  id %= idGen;
  if(adder){
    id += idGen/2;
  }

  for(size_t i = 0; i < numberVec.size(); i++){
    Element_t element(id, numberVec[i], i, numberVec.size());
    produce(element);
  }

}

void URIAnalyzer::setID(int64_t newID){
  id = newID;
}

int64_t URIAnalyzer::getID(){
  return id;
}


