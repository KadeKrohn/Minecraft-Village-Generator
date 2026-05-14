#ifndef CREATECONNECTIONS_H
#define CREATECONNECTIONS_H

#include <mcpp/mcpp.h>
#include <vector>
#include <cmath>

#include "connected_nodes.h"

std::vector<ConnectedNodes> createWPConnections(std::vector<mcpp::Coordinate> nodeset1, 
std::vector<mcpp::Coordinate> nodeset2) ;
std::vector<ConnectedNodes> createHouseConnections(std::vector<mcpp::Coordinate> houseNodes, 
std::vector<mcpp::Coordinate> wpNodes) ;

#endif