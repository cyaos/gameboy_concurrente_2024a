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
  std::vector<FactModel*> models;  // Solvers

  /// Constructor:
  FactWebApp();

  /// Destructor:
  ~FactWebApp();

  /// Called by the web server when the web server is started.
  void start(uint64_t totalSolvers) override;

  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true If this application handled the request, false otherwise
  /// and another chained application should handle it.
  bool handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse, bool dispatch) override;

  /// Called when the web server stops, in order to allow the web application
  /// clean up and finish as well.
  void stop() override;

  /// @brief Read the number(s) inserted by the user and store them in a
  /// vector.
  /// @param httpRequest Server request.
  /// @param httpResponse Server response.
  /// @return Cector with the user numbers.
  std::vector<int64_t> getUserNumber(const std::string& URI) override;

  /// @brief Call the consume forever method.
  /// @return Exit success.
  int run() override;

  /// @brief Consumes the given HttpPackage.
  /// @param HttpPackage Data to be consumed.
  void consume(HttpPackage_t package) override;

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
