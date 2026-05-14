#include "task_c.h"

#include "global_functions.h"
#include "create_connections.h"
#include "create_path.h"

void connect_waypoints(std::vector<mcpp::Coordinate> notConnWPs) {
//Check for empty vectors to prevent seg faults in no waypoints are generated
if (!notConnWPs.empty()) {
//Identifying closest waypoint connections (Primm's Algorithm)~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//creates vector containing node connections using called function for modularity
 std::cout << "Determining Connections..." << std::endl ;

 std::vector<ConnectedNodes> nodeConns = createWPConnections(notConnWPs, notConnWPs) ;

 for (ConnectedNodes c : nodeConns) {
  std::cout << c.startNode << " " << c.endNode << std::endl ;
 }

//Connecting closest waypoints (uses BFS)~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//Does BFS and path creation in function located in seperate file
 std::cout << "Creating Paths..." << std::endl ;

 for (ConnectedNodes connection : nodeConns) {
  std::cout << "Path to " << connection.startNode << " to " << connection.endNode << std::endl ;
  createPath(connection) ;
 }

}
}

void connect_buildings(std::vector<mcpp::Coordinate> notConnWPs, 
std::vector<mcpp::Coordinate> housePos) {
//Similar empty check as in connect_waypoints
if (!housePos.empty()) {
 //Determination of connection uses seperate method (due to different logic needed)
 std::vector<ConnectedNodes> nodeConns = createHouseConnections(housePos, notConnWPs) ;

 std::cout << "Creating House to Waypoint Connections" << std::endl ;
 for (ConnectedNodes c : nodeConns) {
  std::cout << c.startNode << " " << c.endNode << std::endl ;
 }

 std::cout << "Creating Paths to Houses..." << std::endl ;
 for (ConnectedNodes connection : nodeConns) {
  std::cout << "Path to " << connection.startNode << " to " << connection.endNode << std::endl ;
  createPath(connection) ;
 }
}
}

void build_waypoint_structures(std::vector<mcpp::Coordinate> notConnWPs) {
//Generates latern structure at waypoints
 for (mcpp::Coordinate coord : notConnWPs) {
  //uses custom function in global_functions.cpp
  SetBlockAt(coord.x, coord.y, coord.z, mcpp::BlockType(13)) ;
  SetBlockAt(coord.x, coord.y + 1, coord.z, mcpp::BlockType(191)) ;
  SetBlockAt(coord.x, coord.y + 2, coord.z, mcpp::BlockType(191)) ;
  SetBlockAt(coord.x, coord.y + 3, coord.z, mcpp::BlockType(191)) ;
  SetBlockAt(coord.x, coord.y + 4, coord.z, mcpp::BlockType(191)) ;
  SetBlockAt(coord.x, coord.y + 5, coord.z, mcpp::BlockType(124)) ;
 }

}