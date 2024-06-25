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
#include "Organizer.hpp"
#include "Sender.hpp"
#include "Socket.hpp"
#include "FactWebApp.hpp"

const char* const usage =
  "Usage: webserv [port] [handlers]\n"
  "\n"
  "  port        Network port to listen incoming HTTP requests, default "
    DEFAULT_PORT "\n"
  "  handlers     Number of connection handler theads (positive)\n";

void handleSignal(int signal) {
  // SIGINT 2 → Interrupt the current process.
  std::thread::id currentThreadId = std::this_thread::get_id();
  std::cout << "Thread " << currentThreadId << " caught signal " << signal
  << "\n";
  HttpServer::getInstance().stop();  // Stop the webserver execution.
}

HttpServer::HttpServer() {}

HttpServer::~HttpServer() {}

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

  // Associate SIGINT (signal interrupt) with the signal handler function.
  // Allows the program to catch this signal and release resources before
  // termination (Ctrl+C).
  signal(SIGINT, handleSignal);

  // Associate SIGTERM (signal termination) with the signal handler function.
  // Soft terminates the current process (kill).
  signal(SIGTERM, handleSignal);

  try {
    // If valid arguments were sent to the program:
    if (this -> analyzeArguments(argc, argv) == true) {
      // Start the log service:
      Log::getInstance().start();

      // Log the main thread Id:
      this -> logMainThreadId();

      this -> solvedQueue = new Queue<Element_t>();

      this -> organizer = new Organizer();

      this -> organizer -> setConsumingQueue(this -> solvedQueue);
      this -> applications[0] -> setSolvedQueue(this -> solvedQueue);
      this -> applications[1] -> setSolvedQueue(this -> solvedQueue);

      // start webapps
      this -> startApps();

      stopApps = true;  // Web apps must be stopped at some point.

      // initiate all queues as well as the Sender, dispatcher and organizer
      this -> socketQueue = new Queue<Socket>();

      this -> packageQueue = new Queue<HttpPackage_t>();

      this -> idCounter = new int64_t;
      *idCounter = 0;

      this -> sender = new Sender();
      this -> initHttpConnectionHandlers();

      this -> httpDispatcher = new HttpDispatcher();

      this -> organizedQueue = new Queue<std::vector<Element_t>>();

      this -> organizer -> setProducingQueue(this -> organizedQueue);
      this -> sender -> setConsumingQueue(this -> organizedQueue);

      this -> httpDispatcher -> setConsumingQueue(this -> packageQueue);

      // set up app queues:
      for (uint64_t i = 0; i < this -> applications.size(); i++) {
        Queue<HttpPackage_t>* toQueue = applications[i] -> getConsumingQueue();
        this->httpDispatcher->registerRedirect(applications[i] -> getAppKey(),
                                                toQueue);
      }

      this -> httpDispatcher -> startThread();
      this -> organizer -> startThread();
      this -> sender -> startThread();

      this -> applications[0] -> startThread();
      this -> applications[1] -> startThread();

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
      // finishing the server and any further cleaning it requires.

      // Here is were the program stays looped:
      this -> acceptAllConnections();
    }
  } catch (const std::runtime_error& error) {
    std::cerr << "Exception: " << error.what() << std::endl;
  }

  // If applications were started:
  if (stopApps == true) {
    this -> stopApps();  // Stop all web apps.
  }

  this -> finalize();  // Finalize the server execution.

  Log::getInstance().stop();  // Stop the log service.

  return EXIT_SUCCESS;
}

void HttpServer::initHttpConnectionHandlers() {
  httpConnectionHandlers.reserve(this -> maxConnections);
  // Create all Http Connection Handlers threads:
  for (uint64_t i = 0; i < this -> maxConnections; i++) {
    this -> httpConnectionHandlers.push_back(new HttpConnectionHandler);

    // Set the new handler attributes:
    httpConnectionHandlers[i]-> setConsumingQueue(this -> socketQueue);
    httpConnectionHandlers[i] -> setProducingQueue(this -> packageQueue);
    httpConnectionHandlers[i] -> setAppsQueue(this -> applications);
    httpConnectionHandlers[i] -> setID(this -> idCounter);
    httpConnectionHandlers[i] -> setDispatcher(this -> httpDispatcher);
    httpConnectionHandlers[i] -> setSender(this -> sender);

    httpConnectionHandlers[i] -> startThread();
  }
}

void HttpServer::startApps() {
  for (size_t index = 0; index < this -> applications.size(); ++index) {
    this -> applications[index] -> start(maxConnections);
  }
}

void HttpServer::stopApps() {
  // Stop all the web applications, but give them a chance to clean up the
  // resources they used.
  for (size_t index = 0; index < this -> applications.size(); ++index) {
    this -> applications[index] -> stop();
  }
}

void HttpServer::finalize() {
  // Send stop conditions to end the consuming loop:
  for (size_t i = 0; i < this -> maxConnections; i++) {
    Socket emptySocket;  // Stop condition.
    this -> socketQueue -> enqueue(emptySocket);  // Push an empty socket.
  }

  // Wait to finish (join execution threads):
  for (size_t i = 0; i < this -> maxConnections; i++) {
    this -> httpConnectionHandlers[i] -> waitToFinish();  // Join threads.
  }

  std::cout << "Hola 1\n";

  // Free Http Connection Handlers pointers:
  for (size_t i = 0; i < this -> maxConnections; i++) {
    delete this -> httpConnectionHandlers[i];  // Free allocated memory.
  }

  std::cout << "Hola 2\n";

  // Stop threads:
  this -> httpDispatcher -> stop();
  std::cout << "Hola 3\n";

  Element_t organizerStop;
  this -> organizer -> getConsumingQueue() -> enqueue(organizerStop);
  this -> organizer -> waitToFinish();
  std::cout << "Hola 4\n";

  std::vector<Element_t> senderStop;
  this -> sender -> getConsumingQueue() -> enqueue(senderStop);
  this -> sender -> waitToFinish();
  std::cout << "Hola 5\n";

  // Free instance pointers:
  delete this -> httpDispatcher;
  std::cout << "Hola 6\n";
  delete this -> organizer;
  std::cout << "Hola 7\n";
  delete this -> sender;
  std::cout << "Hola 8\n";
  delete this -> idCounter;
  std::cout << "Hola 9\n";

  // Free queue pointers:
  delete this -> socketQueue;
  std::cout << "Hola 10\n";
  delete this -> packageQueue;
  std::cout << "Hola 11\n";
  delete this -> solvedQueue;
  std::cout << "Hola 12\n";
  delete this -> organizedQueue;
  std::cout << "Hola 13\n";

  std::cout << "Hola A\n";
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

void HttpServer::handleClientConnection(Socket& socket) {
  Log::append(Log::INFO, "New Connection", "");
  socketQueue -> enqueue(socket);
}
