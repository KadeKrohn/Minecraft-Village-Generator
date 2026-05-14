#ifndef CREATEPATH_H
#define CREATEPATH_H

#include <mcpp/mcpp.h>
#include <cmath>

#include "connected_nodes.h"
#include "linked_list.h"
#include "queue.h"

#include "global_functions.h"

void createPath(ConnectedNodes connection) ;
mcpp::Coordinate* getAdjacent(mcpp::Coordinate coord, 
mcpp::Coordinate goal, int& coords) ;

#endif 