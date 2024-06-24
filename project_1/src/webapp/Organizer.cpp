// Copyright 2024 GameBoy

#include <utility>
#include "Organizer.hpp"

// Organizer::Organizer(Queue<Element_t>* consumingQueue, int64_t maxKey)
//     : Dispatcher<std::int64_t, Element_t>(consumingQueue) {
//   this->maxKey = maxKey;
// }

Organizer::Organizer():
Assembler() {
  results = new std::map<int64_t, std::vector<Element_t>>();
}

void Organizer::consume(Element_t element) {
  // get the id of the element:
//   const std::int64_t& key = extractKey(element);
//   const auto& itr = this->toQueues.find(key);

//   if (itr != this->toQueues.end()) {
//     itr->second->enqueue(element);  // add the element to the corresponding
//                                     // queue
//   }
  std::map<int64_t, std::vector<Element_t>>::iterator itr;
  int64_t actualID = element.id;
  itr = results->find(actualID);
  if (itr == results->end()) {
    Element_t defElem;
    defElem.id = -1;
    std::vector<Element_t> newVec(element.size, defElem);
    // newVec.resize(element.size);
    newVec[element.order] = element;
    results->insert(std::make_pair(actualID, newVec));
    itr = results->find(actualID);
  }
  itr->second[element.order] = element;
  int64_t emptys = 0;
  for (size_t i = 0; i < itr->second.size(); i++) {
    if (itr->second[i].id == -1) {
      emptys++;
    }
  }
  if (emptys == 0) {
    produce(itr->second);
  }
}

int Organizer::run() {
  this -> consumeForever();

  return EXIT_SUCCESS;
}

// std::int64_t Organizer::extractKey(const Element_t& element) const {
//   std::int64_t key;
//   key = element.id;
//   if (!(key >= 0 && key < maxKey)) {
//     throw std::runtime_error("organizer: invalid key");
//   }
//   return key;
// }

Organizer::~Organizer() {
  if (this->getConsumingQueue()) {
    delete this->getConsumingQueue();
    this->setConsumingQueue(nullptr);
  }
}
