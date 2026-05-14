#ifndef TASK_C
#define TASK_C

#include <vector>
#include <iostream>
#include <cmath>
#include "plots.h"

void connect_waypoints(std::vector<mcpp::Coordinate> notConnWPs) ;
void connect_buildings(std::vector<mcpp::Coordinate> notConnWPs,
std::vector<mcpp::Coordinate> housePos) ;
void build_waypoint_structures(std::vector<mcpp::Coordinate> notConnWPs) ;

#endif