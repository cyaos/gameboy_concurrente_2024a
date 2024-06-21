#include "Sender.hpp"

Sender::Sender(Queue<Element_t>* consumingQueue, HttpPackage_t& httpPackage)
    : Consumer<Element_t>(consumingQueue) {
  setHttpPackage(httpPackage);
  int64_t amountConsumed = 0;
}

Sender::~Sender() {}

void Sender::consume(Element_t element) {
  buildHtml(element);
  amountConsumed++;
  if (amountConsumed == element.size) {
    httpPackage.httpResponse.send();
    amountConsumed == 0;
  }
}

int Sender::run() {
  this -> consumeForever();

  return EXIT_SUCCESS;
}


void Sender::buildHtml(Element_t element) {
  // Set the headers:
  HttpResponse& httpResponse = httpPackage.httpResponse;
  httpResponse.setHeader("Server", "AttoServer v1.0");
  httpResponse.setHeader("Content-type", "text/html; charset=ascii");

  try {
    std::string title =
        "Prime factorization of " + std::to_string(element.inputNumber);
    std::string number = std::to_string(element.inputNumber);

    httpResponse.body()
        << "<!DOCTYPE html>\n"  // Operator "<<" overloaded.
        << "<html lang=\"en\">\n"
        << "  <meta charset=\"ascii\"/>\n"
        << "  <title>" << title << "</title>\n"
        << "  <style>body {font-family: monospace} .err {color: red}</style>\n"
        << "  <h1>" << title << "</h1>\n";

    if (element.inputNumber > 1 && element.result.empty()) {
      // In case of a prime number:
      httpResponse.body() << "  <h2>" << number << "</h2>\n"
                          << "  <p>" << number << " is prime</p>\n";

    } else if (element.inputNumber > 1 && !element.result.empty()) {
      // In case of a composite number with a prime factorization:
      httpResponse.body() << "  <h2>" << number << "</h2>\n"
                          << "  <p>" << number << " = ";
      for (int64_t j = 0; j < (int64_t)element.result.size(); j += 2) {
        httpResponse.body()
            << element.result[j] << "<sup>" << element.result[j + 1] << " </sup>";
      }

      httpResponse.body() << "</p>\n";

    } else if (element.inputNumber == 1) {
      // If the number is 1, wich is not prime neither composite:
      httpResponse.body() << "  <h2>1</h2>\n"
                          << "  <p>1 it's not prime neither composite\n"
                          << "  its only factor its itselft</p>\n";

    } else if (element.inputNumber <= 0) {
      // If the number is 0 or a negative number:
      httpResponse.body() << "  <h2 class=\"err\">" << number << "</h2>\n"
                          << "  <p>" << number << ": invalid number</p>\n";
    }

    httpResponse.body() << "  <hr><p><a href=\"/fact\">Back</a></p>\n"
                        << "</html>\n";

  } catch (const std::exception& e) {
    // In case of error:
    std::string title = "Invalid request";
    httpResponse.body() << "<!DOCTYPE html>\n"
                        << "<html lang=\"en\">\n"
                        << "  <meta charset=\"ascii\"/>\n"
                        << "  <title>" << title << "</title>\n"
                        << "  <style>body {font-family: monospace} .err "
                           "{color: red}</style>\n"
                        << "  <h1 class=\"err\">" << title << "</h1>\n"
                        << "  <p>Invalid request for factorization</p>\n"
                        << "  <hr><p><a href=\"/fact\">Back</a></p>\n"
                        << "</html>\n";

  }
}

void stop() {}
