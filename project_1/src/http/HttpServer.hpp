// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#ifndef HTTPSERVER_H
#define HTTPSERVER_H

#include <unistd.h>
#include <csignal>
#include <thread>
#include <vector>

#include "Organizer.hpp"
#include "Sender.hpp"
#include "HttpDispatcher.hpp"
#include "Queue.hpp"
#include "HttpConnectionHandler.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "TcpServer.hpp"

#define DEFAULT_PORT "8080"

class HttpApp;  // Forward declaration.

/**
@brief Implements a minimalist web server.

A web server is a software that listens for client connections, accepts them,
waits for requests of resources, and answers the requests. All communications
with clients are following the rules of the HTTP (HyperText Transfer Protocol).

A HttpServer is a stand-alone object, you do not require to inherit a class.
A webserver should be a generic software that may be used for many applications.
A web application is a piece of software that deals with a specific domain,
e.g: a marble shop, a video game, a newspaper, and so on. Your HttpServer can be
connected with an arbitrary number of web applications. The following code shows
how the server can answer requests of 2 different applications, one for lottery
results and other for pets.

```cpp
int main(int argc, char* argv[]) {
  // Create the web server
  HttpServer httpServer;
  // Create some web applications
  LotteryWebApp lotteryWebApp;
  PetsWebApp petsWebApp;
  // Register the web application(s) with the web server
  httpServer.chainWebApp(&lotteryWebApp);
  httpServer.chainWebApp(&petsWebApp);
  // Start the web server
  return httpServer.run(argc, argv);
}
```

In the previous code, when a request arrives, the server asks the lottery
application to examine the request. The lottery application will study the
HttpRequest fields (e.g: URI) to determine if the request is about lottery.
In such case, the web application returns true to the server indicating it
managed the request. If the application returns false, indicates the server
that the request was not intended for the lottery application, and the server
repeats the process with the following application in the chain: the pets
application. If no application manages the request, a 404 Not-found response
is sent to the client.
*/
class HttpServer : public TcpServer {
  DISABLE_COPY(HttpServer);

 private:
  /// Constructor.
  /// Singleton. Implement code in run method instead.
  HttpServer();

 protected:
  /// Lookup criteria for searching network information about this host:
  struct addrinfo hints;

  /// TCP port where this web server will listen for connections:
  const char* port = DEFAULT_PORT;

  /// Chain of registered web applications. Each time an incoming HTTP request
  /// is received, the request is provided to each application of this chain.
  /// If an application detects the request is for it, the application will
  /// call the httpResponse.send() and the chain stops. If no web app serves
  /// the request, the not found page will be served.
  std::vector<HttpApp*> applications;

  /// Vector of Http Connection Handlers.
  std::vector<HttpConnectionHandler*> httpConnectionHandlers;

  /// Max ammount of HttpConnectionHandlers the web server can manage
  /// simultaneously.
  uint64_t maxConnections;

  /// Queue of sockets pointers for the httpConnectionHandlers to consume from.
  Queue<Socket>* socketQueue;
  Queue<HttpPackage_t>* packageQueue;

  ///
  Queue<Element_t>* solvedQueue;

  ///
  Queue<std::vector<Element_t>>* organizedQueue;

  /// Dispatcher object that assigns request to specific web apps according to
  /// their key/identifier.
  HttpDispatcher* httpDispatcher;
  Organizer* organizer;
  Sender* sender;
  int64_t* idCounter;

 public:
  /// Destructor. Singleton. Implement code in stop method instead.
  ~HttpServer();

  /// Static method. The instance of the unique HttServer object is created the
  /// first time this method is called.
  static HttpServer& getInstance() {
    static HttpServer server;
    return server;
  }

  /// Registers a web application to the chain.
  void chainWebApp(HttpApp* application);

  /// Start the web server for listening client connections and HTTP requests.
  int64_t run(int argc, char* argv[]);

  /// Stop the web server. The server may stop not immediately. It will stop
  /// for listening further connection requests at once, but pending HTTP
  /// requests that are enqueued will be allowed to finish.
  void stop();

  /// Free resources like allocated memory and join execution threads before
  /// program termination.
  void finalize();

  /// Indifinetelly listen for client connection requests and accept all of them
  /// For each accepted connection request, the virtual onConnectionAccepted()
  /// will be called. Inherited classes must override that method.
  void listenForever(const char* port);

  /// Log ID of the main thread.
  void logMainThreadId() const;

 protected:
  /// Analyze the command line arguments sent to the program.
  /// @return true if program can continue execution, false otherwise.
  bool analyzeArguments(int argc, char* argv[]);

  /// Create a certain ammount of Http Connection Handlers that will asume the
  /// role of execution threads to make the webserver concurrent.
  void initHttpConnectionHandlers();

  /// Start all registered applications, given them a chance to build their
  /// data structures just before starting to run.
  void startApps();

  /// Stop all running applications, given them a chance to clean their data
  /// structures.
  void stopApps();

  /// This method is called each time a client connection request is accepted.
  /// Overrides the method defined in TCP Server class.
  void handleClientConnection(Socket& socket) override;

  /// Called each time an HTTP request is received. Web server should analyze
  /// the request object and assemble a response with the response object.
  /// Finally send the response calling the httpResponse.send() method.
  /// @return true on success and the server will continue handling further
  /// HTTP requests, or false if server should stop accepting requests from
  /// this client (e.g: HTTP/1.0)
  // virtual bool handleHttpRequest(HttpRequest& httpRequest,
  // HttpResponse& httpResponse);

  /// Route, that provide an answer according to the URI value.
  /// For example, home page is handled different than a number.
  // bool route(HttpRequest& httpRequest, HttpResponse& httpResponse);

  /// Sends a page for a non found resouce in this server. This method is called
  /// if none of the registered web applications handled the request.
  /// If you want to override this method, create a web app, e.g NotFoundWebApp
  /// that reacts to all URIs, and chain it as the last web.
  // bool serveNotFound(HttpRequest& httpRequest, HttpResponse& httpResponse);
};

#endif  // HTTPSERVER_H
