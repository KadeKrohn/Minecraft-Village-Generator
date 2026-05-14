#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <mcpp/mcpp.h>

class Node {
 public:
  Node() ;
  Node(mcpp::Coordinate*) ;
  ~Node() ;
  mcpp::Coordinate* getData() ;
  Node* getPrev() ;
  void setPrev(Node* node) ;

  //need to make private again once fixed
  mcpp::Coordinate* data ;
  Node* next ;
  Node* prev ;

  //allows custom objects to access node methods as the objects hold nodes
  friend class LinkedList ;
  friend class Queue ;
} ;

class LinkedList {
 public:
  LinkedList() ;
  ~LinkedList() ;

  void print() ;
  void clear() ;
  void add(mcpp::Coordinate*) ;
  Node* getNode(mcpp::Coordinate* coord) ; 
  bool contains(mcpp::Coordinate* coord) ;

 private:
  Node* head ;
} ;

#endif