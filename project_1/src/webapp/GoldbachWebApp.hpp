// Copyright 2024 GameBoy

#ifndef GOLDBACHWEBAPP_HPP
#define GOLDBACHWEBAPP_HPP

#include <vector>
#include <string>

#include "HttpApp.hpp"
#include "GoldbachModel.hpp"

/// @brief A web application that checks goldbach conjecture
class GoldbachWebApp : public HttpApp {
  /// Objects of this class cannot be copied.
  DISABLE_COPY(GoldbachWebApp);

 public:
  std::vector<GoldbachModel*> models;  // Solvers.

  /// Constructor:
  GoldbachWebApp();

  /// Destructor:
  ~GoldbachWebApp();

  /// Called by the web server when the web server is started
  void start(uint64_t totalSolvers) override;

  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true If this application handled the request, false otherwise
  /// and another chained application should handle it.
  bool handleHttpRequest(HttpRequest& httpRequest,
                        HttpResponse& httpResponse, bool dispatch) override;

  /// Called when the web server stops, in order to allow the web application
  /// clean up and finish as well.
  void stop() override;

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

  /// Handle a HTTP request that starts with "/goldbach"
  /// @return true if the request was handled, false if it must be
  /// handled by another application
  bool serveGoldbach(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /// @brief read the number(s) inserted by the user and store them in a
  /// vector
  /// @param httpRequest server request
  /// @param httpResponse server response
  /// @return the vector with the numbers
  std::vector<int64_t> getUserNumber(const std::string& URI) override;
};

#endif  // GOLDBACHWEBAPP_HPP
