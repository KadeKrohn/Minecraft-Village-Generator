#ifndef QUEUE_H
#define QUEUE_H

#include "linked_list.h"

class Queue {
 public:
  Queue() ;
  ~Queue() ;
  void enqueue(mcpp::Coordinate* coord) ;
  mcpp::Coordinate* dequeue() ;
  bool isEmpty() ;

 private:
  Node* front ;
  Node* back ;
};

#endif