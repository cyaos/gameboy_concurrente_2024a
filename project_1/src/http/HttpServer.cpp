// Copyright 2021 Jeisson Hidalgo-Cespedes. Universidad de Costa Rica. CC BY 4.0

#include <cassert>
#include <stdexcept>
#include <string>

#include "HttpApp.hpp"
#include "HttpServer.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include "Log.hpp"
#include "NetworkAddress.hpp"
#include "Socket.hpp"

// TODO(you): Implement connection handlers argument.
const char* const usage =
  "Usage: webserv [port] [handlers]\n"
  "\n"
  "  port        Network port to listen incoming HTTP requests, default "
    DEFAULT_PORT "\n"
  "  handlers     Number of connection handler theads (positive)\n";

HttpServer::HttpServer() {
}

HttpServer::~HttpServer() {
}

void HttpServer::listenForever(const char* port) {
  return TcpServer::listenForever(port);
}

void HttpServer::chainWebApp(HttpApp* application) {
  assert(application);
  this -> applications.push_back(application);
}

int64_t HttpServer::run(int argc, char* argv[]) {
  // Bool flag that determine if at some point all web apps must be stopped.
  // false → don't stop web apps.
  // true  → stop web apps.
  bool stopApps = false;

  try {
    // If valid arguments were sent to the program:
    if (this -> analyzeArguments(argc, argv) == true) {
      // Start the log service:
      Log::getInstance().start();

      // Log the main thread Id:
      this -> logMainThreadId();

      // Start all web applications:
      this -> startApps();
      stopApps = true;  // web apps must be stopped at some point.

      // TODO(you) crear las instancias de la cadena de producción.
      // Definir la comunicación entre los elementos de la cadena de producción.
      // Siguiendo el ejemplo de ProducerConsumerTest.cpp.
      // Iniciar los elementos de la cadena de producción.

      // Initiate the production chain:
      this -> createHttpConnectionHandlers();

      // Start waiting for connections:
      this -> listenForConnections(this -> port);  // tcpserver function.

      const NetworkAddress& address = this -> getNetworkAddress();

      Log::append(Log::INFO, "webserver", "Listening on " + address.getIP()
        + " port " + std::to_string(address.getPort()));

      // Accept all client connections. The main process will get blocked
      // running this method and will not return. When HttpServer::stop() is
      // called from another execution thread, an exception will be launched
      // that stops the acceptAllConnections() invocation and enters in the
      // catch below. Then, the main thread can continue stopping apps,
      /// finishing the server and any further cleaning it requires.

      // Éste método no detiene inmediatamente el programa, sino que espera a
      // un nuevo request para que falle e irse al catch.
      // Se debe hacer otra consulta para detener al servidor.

      // Aquí es donde el programa se queda enciclado:
      this -> acceptAllConnections();
    }
  } catch (const std::runtime_error& error) {
    std::cerr << "error: " << error.what() << std::endl;
    // llamar a wait to finish (ProducerConsumerTest)
    // TODO(you) Detener los elementos de la cadena de producción.
  }

  // If applications were started:
  if (stopApps == true) {
    this -> stopApps();
  }

  Log::getInstance().stop();  // Stop the log service.

  return EXIT_SUCCESS;
}

void HttpServer::createHttpConnectionHandlers() {
  this -> socketQueue = new Queue<Socket>;
  this -> httpConnectionHandlers.resize(maxConnections);

  // Create all Http Connection Handlers:
  for (uint64_t i = 0; i < this -> maxConnections; i++) {
    // Create a new HttpConnectionHandler pointer:
    HttpConnectionHandler* newHandler = new HttpConnectionHandler;

    newHandler -> applications = &this -> applications;
    newHandler -> socketQueue = this -> socketQueue;

    // newHandler -> setApplicationsVector(&this -> applications);


    this -> httpConnectionHandlers.push_back(newHandler);

    newHandler -> startThread();
  }
}

void HttpServer::startApps() {
  for (size_t index = 0; index < this -> applications.size(); ++index) {
    this -> applications[index] -> start();
  }
}

void HttpServer::stopApps() {
  // Stop all the web applications, but give them a chance to clean up the
  // resources they used.
  for (size_t index = 0; index < this -> applications.size(); ++index) {
    this -> applications[index] -> stop();
  }
}

void HttpServer::stop() {
  // Stop listening for incoming client connection requests. When stopListing()
  // method is called (maybe by a secondary thread), the web server (running
  // by the main thread) will stop executing the acceptAllConnections() method.
  this -> stopListening();
}

bool HttpServer::analyzeArguments(int argc, char* argv[]) {
  // Traverse command-line arguments to verify if the user typed help:
  for (uint64_t index = 1; index < (uint64_t) argc; ++index) {
    const std::string argument = argv[index];  // Get current argument.

    // Display program usage if help is sent as an argument:
    if (argument.find("help") != std::string::npos) {
      std::cout << usage;
      return false;  // The program can't continue its execution.
    }
  }

  // Program arguments:
  // argv[0] → program name
  // argv[1] → port
  // argv[2] → max_connections

  // If the program recieved 2 or more arguments:
  if (argc >= 2) {
    this -> port = argv[1];  // Use the port sent by the user.
  }

  // If the program recieved 3 arguments:
  if (argc == 3) {
    // If 0 or negative number was sent as number of HttpConnectionHandlers:
    if (0 >= std::stoll(argv[2])) {
      std::cout << usage;
      return false;

    } else {
      // Use number of HttpConnectionHandlers sent by the user:
      this -> maxConnections = std::stoll(argv[2]);
    }
  } else {
    this -> maxConnections = std::thread::hardware_concurrency();
  }

  return true;  // The program can continue its execution.
}

void HttpServer::logMainThreadId() const {
    // Get main the thread Id:
    std::thread::id mainThreadId = std::this_thread::get_id();

    // Convert the gotten Id to std::string type:
    std::ostringstream oss;
    oss << mainThreadId;
    std::string mainThreadIdStr = oss.str();

    // Log the main thread Id value:
    Log::getInstance().write
    (Log::MessageType::INFO, "mainthread", "Main thread ID: " +mainThreadIdStr);
}

/*void HttpServer::handleClientConnection(Socket& client) {
  // TODO(you): Make this method concurrent. Store client connections (sockets)
  // into a collection (e.g thread-safe queue) and stop in web server.

  // TODO(you): Move following loop to a consumer HttpConnectionHandler class.

  // While the same client asks for HTTP requests in the same connection:
  while (true) {
    // Create an object that parses the HTTP request from the socket:
    HttpRequest httpRequest(client);

    // If the request is not valid or an error happened:
    if (httpRequest.parse() == false) {
      // Non-valid requests are normal after a previous valid request. Do not
      // close the connection yet, because the valid request may take time to
      // be processed. Just stop waiting for more requests.
      break;
    }

    // A complete HTTP client request was received. Create an object for the
    // server responds to that client's request:
    HttpResponse httpResponse(client);

    // Give subclass a chance to respond the HTTP request:
    // Pasa los parámetros por copia, no por referencia.
    // Retorna un booleano indicando si se pudo o no manejar el request enviado.
    const bool handled = this -> handleHttpRequest(httpRequest, httpResponse);

    // If subclass did not handle the request or the client used HTTP/1.0:
    if (!handled || httpRequest.getHttpVersion() == "HTTP/1.0") {
      // The socket will not be more used, so close the connection:
      client.close();
      break;
    }

    // This version handles just one client request per connection.
    // TODO(you): Remove this break after parallelizing this method.
    // Se elimina ya que la conexión debe seguir recibiendo requests de un mismo
    // socket.
    break;
  }
}*/

void HttpServer::handleClientConnection(Socket& client) {
  std::cout << "new connection\n";
  this -> socketQueue -> enqueue(client);
}

// TODO(you): Move the following methods to your HttpConnectionHandler.

/*
bool HttpServer::handleHttpRequest(HttpRequest& httpRequest,
    HttpResponse& httpResponse) {
  // Print the IP and port from client:
  const NetworkAddress& address = httpRequest.getNetworkAddress();
  Log::append(Log::INFO, "connection",
    std::string("connection established with client ") + address.getIP()
    + " port " + std::to_string(address.getPort()));

  // Print HTTP request:
  Log::append(Log::INFO, "request", httpRequest.getMethod()
    + ' ' + httpRequest.getURI()
    + ' ' + httpRequest.getHttpVersion());

  return this -> route(httpRequest, httpResponse);
}*/

// TODO(you): Provide HttpConnectionHandler access to the array of web apps.

/*
bool HttpServer::route(HttpRequest& httpRequest, HttpResponse& httpResponse) {
  // Traverse the chain of applications:
  for (size_t index = 0; index < this -> applications.size(); ++index) {
    // If this application handles the request:
    HttpApp* app = this -> applications[index];
    if (app -> handleHttpRequest(httpRequest, httpResponse)) {
      return true;
    }
  }

  // Unrecognized request:
  return this -> serveNotFound(httpRequest, httpResponse);  // false.
}*/

/*
bool HttpServer::serveNotFound(HttpRequest& httpRequest
  , HttpResponse& httpResponse) {
  (void)httpRequest;

  // Set HTTP response metadata (headers)
  httpResponse.setStatusCode(404);
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  // Build the body of the response
  std::string title = "Not found";
  httpResponse.body() << "<!DOCTYPE html>\n"
    << "<html lang=\"en\">\n"
    << "  <meta charset=\"ascii\"/>\n"
    << "  <title>" << title << "</title>\n"
    << "  <style>body {font-family: monospace} h1 {color: red}</style>\n"
    << "  <h1>" << title << "</h1>\n"
    << "  <p>The requested resouce was not found on this server.</p>\n"
    << "  <hr><p><a href=\"/\">Homepage</a></p>\n"
    << "</html>\n";

  // Send the response to the client (user agent):
  return httpResponse.send();
}*/
