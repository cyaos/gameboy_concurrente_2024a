// Copyright 2024 GameBoy

#include "URIAnalyzer.hpp"

URIAnalyzer::URIAnalyzer() {}

URIAnalyzer::~URIAnalyzer() {}

int URIAnalyzer::run() {
  //  this -> consumeForever();
  return EXIT_SUCCESS;
}

void URIAnalyzer::consume(HttpPackage httpPackage) {
  if (httpPackage.httpRequest.getMethod() == "GET"
    && httpPackage.httpRequest.getURI() == "/fact") {
    // this -> serveHomepage(httpPackage.httpRequest, httpPackage.httpResponse);
  }

  if (httpPackage.httpRequest.getMethod() == "GET"
    && httpPackage.httpRequest.getURI() == "/gold") {
    // this -> serveHomepage(httpPackage.httpRequest, httpPackage.httpResponse);
  }
}
