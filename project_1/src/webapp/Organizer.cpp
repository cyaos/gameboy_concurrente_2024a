#include "Organizer.hpp"

Organizer::Organizer(Queue<Element_t>* consumingQueue) : Dispatcher<std::int64_t, Element_t>(consumingQueue) {
}

void Organizer::consume(Element_t element) {
  
}

std::int64_t Organizer::extractKey(const Element_t& element) const {
  std::int64_t key;
  return key;
}

Organizer::~Organizer(){
    if (this -> getConsumingQueue()) {
    delete this -> getConsumingQueue();
    this -> setConsumingQueue(nullptr);
  }
}