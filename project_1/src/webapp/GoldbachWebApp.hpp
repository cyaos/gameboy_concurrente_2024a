// Copyright 2024 GameBoy

#ifndef GOLDBACHWEBAPP_HPP
#define GOLDBACHWEBAPP_HPP

#include <vector>

#include "HttpApp.hpp"

/**
@brief A web application that checks goldbach conjecture
*/
class GoldbachWebApp : public HttpApp {
  /// Objects of this class cannot be copied.
  DISABLE_COPY(GoldbachWebApp);

 public:
  /// Constructor:
  GoldbachWebApp();

  /// Destructor:
  ~GoldbachWebApp();

  /// Called by the web server when the web server is started
  void start() override;
  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true If this application handled the request, false otherwise
  /// and another chained application should handle it.

  bool handleHttpRequest(HttpRequest& httpRequest,
                         HttpResponse& httpResponse) override;
  /// Called when the web server stops, in order to allow the web application
  /// clean up and finish as well.

  void stop() override;

 protected:
  /// Handle HTTP requests. @see HttpServer::handleHttpRequest()
  /// @return true If this application handled the request, false otherwise
  /// Sends the homepage as HTTP response
  bool serveHomepage(HttpRequest& httpRequest, HttpResponse& httpResponse);

  bool showResult(HttpRequest& httpRequest, HttpResponse& httpResponse,
                  int64_t number, std::vector<int64_t> result) override;
  /// Handle a HTTP request that starts with "/goldbach"
  /// @return true if the request was handled, false if it must be
  /// handled by another application
  bool serveGoldbach(HttpRequest& httpRequest, HttpResponse& httpResponse,
                     int64_t number, std::vector<int64_t> result);

  bool getUserNumber(HttpRequest& httpRequest, HttpResponse& httpResponse,
                     std::vector<int64_t>* num) override;
};

#endif  // GOLDBACHWEBAPP_HPP
