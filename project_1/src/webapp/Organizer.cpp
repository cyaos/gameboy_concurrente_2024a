// Copyright 2024 GameBoy

#include <utility>

#include "Organizer.hpp"

Organizer::Organizer():
Assembler() {
  // initialize the map with the results
  results = new std::map<int64_t, std::vector<Element_t>>();
}

void Organizer::consume(Element_t element) {
  // initialize the iterator
  std::map<int64_t, std::vector<Element_t>>::iterator itr;
  // ID of the element that is going to be inserted
  int64_t actualID = element.id; 
  // verifies if theres already some vector with the same ID in the map
  itr = results -> find(actualID);
  // in case that this is the first itr with this ID
  if (itr == results -> end()) {
    // creates a new vector with default elements and the size of the response
    Element_t defElem;
    defElem.id = -1;
    std::vector<Element_t> newVec(element.size, defElem);
    // inserts the new element in the new vector
    newVec[element.order] = element;
    results -> insert(std::make_pair(actualID, newVec));
    // the iterator now points to the new element
    itr = results -> find(actualID);
  }
  // inserts the element in the corresponding vector
  itr -> second[element.order] = element;
  int64_t emptys = 0;

  for (size_t i = 0; i < itr -> second.size(); i++) {
    if (itr -> second[i].id == -1) {
      // counts how many empty slots are in the vector
      emptys++;
    }
  }

  if (emptys == 0) {
    // if there are no empty spaces, the results are ready to be printed
    produce(itr -> second);
  }
}

int Organizer::run() {
  this -> consumeForever();

  return EXIT_SUCCESS;
}

Organizer::~Organizer() {
  if (this -> getConsumingQueue()) {
    delete this -> getConsumingQueue();
    this -> setConsumingQueue(nullptr);
  }
  if (this-> results) {
    results->clear();
    delete results;

  }
}
