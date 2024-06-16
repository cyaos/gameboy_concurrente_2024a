// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#ifndef FACTWEBAPP_HPP
#define FACTWEBAPP_HPP

#include <string>
#include <vector>

#include "HttpApp.hpp"
#include "FactModel.hpp"
#include "URIAnalyzer.hpp"

/// @brief A web application that calculates prime factors of a
/// series of numbers.
class FactWebApp : public HttpApp {
  /// Objects of this class cannot be copied.
  DISABLE_COPY(FactWebApp);

 public:
  size_t totalSolvers;

  URIAnalyzer uriAnalyzer;

  std::vector<FactModel*>* factModels;  // Solvers.

  //  Orderer orderer;

  //  Sender sender;

  //  Builder builder;

  /// Constructor:
  FactWebApp();

  /// Destructor:
  ~FactWebApp();

  /// Called by the web server when the web server is started.
  void start(size_t totalSolvers);

  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true If this application handled the request, false otherwise
  /// and another chained application should handle it.
  bool handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) override;

  /// Called when the web server stops, in order to allow the web application
  /// clean up and finish as well.
  void stop() override;

  /// @brief read the number(s) inserted by the user and store them in a
  /// vector
  /// @param httpRequest server request
  /// @param httpResponse server response
  /// @return the vector with the numbers
  std::vector<int64_t> getUserNumber(const std::string& URI) override;

  /// ...
  int run() override;

  /// @brief Consumes the given HttpPackage.
  /// @param HttpPackage Data to be consumed.
  void consume(HttpPackage_t httpPackage) override;

 protected:
  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true If this application handled the request, false otherwise
  /// Sends the homepage as HTTP response
  bool serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /// Handle a HTTP request that starts with "/fact"
  /// @return true if the factorization was handled, false if it must be
  /// handled by another application
  bool serveFactorization(HttpRequest& httpRequest,
  HttpResponse& httpResponse);
};

#endif  // FACTWEBAPP_HPP
