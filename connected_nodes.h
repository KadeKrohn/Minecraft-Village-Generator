#ifndef CONNECTEDNODES_H
#define CONNECTEDNODES_H

#include <mcpp/mcpp.h>

class ConnectedNodes {
 public:
  mcpp::Coordinate startNode ;
  mcpp::Coordinate endNode ;

 ConnectedNodes(mcpp::Coordinate startNode, mcpp::Coordinate endNode) ;
} ;

#endif