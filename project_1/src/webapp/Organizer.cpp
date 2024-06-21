// Copyright 2024 GameBoy

#include "Organizer.hpp"

Organizer::Organizer(Queue<Element_t>* consumingQueue, int64_t maxKey)
    : Dispatcher<std::int64_t, Element_t>(consumingQueue) {
  this->maxKey = maxKey;
}

void Organizer::consume(Element_t element) {
  // get the id of the element:
  const std::int64_t& key = extractKey(element);
  const auto& itr = this->toQueues.find(key);

  if (itr != this->toQueues.end()) {
    itr->second->enqueue(element);  // add the element to the corresponding
                                    // queue
  }
}

int Organizer::run() {
  this -> consumeForever();

  return EXIT_SUCCESS;
}

std::int64_t Organizer::extractKey(const Element_t& element) const {
  std::int64_t key;
  key = element.id;
  if (!(key >= 0 && key < maxKey)) {
    throw std::runtime_error("organizer: invalid key");
  }
  return key;
}

Organizer::~Organizer() {
  if (this->getConsumingQueue()) {
    delete this->getConsumingQueue();
    this->setConsumingQueue(nullptr);
  }
}
