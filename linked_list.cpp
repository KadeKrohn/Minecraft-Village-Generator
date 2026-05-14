#include "linked_list.h"

LinkedList::LinkedList() {
 this->head = nullptr ;
}

LinkedList::~LinkedList() {
 Node* current = this->head;
  while (current != nullptr) {
   Node* temp = current;
   current = current->next;
   delete temp;
  }
}

//adds new element to the front of the linked list
void LinkedList::add(mcpp::Coordinate* coord) {
 Node* node = new Node(coord) ;
 node->next = this->head ;
 this->head = node;
}

//searches linked list for parsed node and returns if it is found
Node* LinkedList::getNode(mcpp::Coordinate* coord) {
 Node* foundNode = nullptr ;
 Node* current = this->head ;

 while (current != nullptr) {
  if (current->data->x == coord->x && 
   current->data->y == coord->y && 
   current->data->z == coord->z) {
    foundNode = current ;
  }
   current = current->next ;
  }
   return foundNode ;
}

bool LinkedList::contains(mcpp::Coordinate* coord) {
 bool listContains = false ;
 Node* curr = this->head ;

 while (curr != nullptr) {
  if (curr->data->x == coord->x &&
  curr->data->y == coord->y &&
  curr->data->z == coord->z) {
   listContains = true ;
  }
  curr = curr->next ;
  }

 return listContains ;
}

//for testing
void LinkedList::print() {
 Node* current = this->head ;

 while(current != nullptr) {
  std::cout << *(current->data) << std::endl;
  current = current->next ;
 }
}

void LinkedList::clear() {
 Node* curr = this->head ;

 while (curr != nullptr) {
  Node* temp = curr ;
  curr = curr->next ;
  delete temp->data ;
  delete temp ;
 }

 this->head = nullptr ;
}

//nodes hold the current coord and a pointer to the previous and next coordinate data to allow for backtracking
Node::Node() {
 this->prev = nullptr ;
 this->data = nullptr ;
 this->next = nullptr ;
}

Node::Node(mcpp::Coordinate* coord) {
 this->prev = nullptr ;
 this->data = coord ;
 this->next = nullptr ;
}

mcpp::Coordinate* Node::getData() {
 return this->data ;
}

Node* Node::getPrev() {
 return this->prev ;
}

void Node::setPrev(Node* node) {
 this->prev = node ;
}

Node::~Node() {
 //maybe add stuff as needed
}