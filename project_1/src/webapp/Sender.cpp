#include "Sender.hpp"

Sender::Sender(Queue<Element_t>* consumingQueue, HttpPackage& httpPackage)
    : Consumer<Element_t>(consumingQueue) {
  setHttpPackage(httpPackage);
}

Sender::~Sender() {}

void Sender::consume(Element_t element) {
  std::string html = buildHtml(element);
}

std::string Sender::buildHtml(Element_t element) {}

void stop() {}
