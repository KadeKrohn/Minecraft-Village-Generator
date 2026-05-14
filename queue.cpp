#include "queue.h" 

Queue::Queue() {
 this->front = nullptr ;
 this->back = nullptr ;
}

Queue::~Queue() {
 //maybe add later
}

void Queue::enqueue(mcpp::Coordinate* coord) {
 Node* node = new Node(coord) ;

 if (this->front == nullptr) {
  this->front = node ;
  this->back = node ;
 } else {
  this->back->next = node ;
  this->back = node ;
 }
}

//returns node at the front of the queue and removes it from the queue
mcpp::Coordinate* Queue::dequeue() {
 mcpp::Coordinate* NewData = nullptr ;

 if (this->front != nullptr) {
  Node* temp = this->front ;
  NewData = temp->data ;
  this->front = this->front->next ;

  if (this->front == nullptr) {
   this->back = nullptr ;
  }
  delete temp ;
 }

 return NewData ;
}

bool Queue::isEmpty() {
 return this->front == nullptr ;
}