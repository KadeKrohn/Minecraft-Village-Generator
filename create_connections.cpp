#include "create_connections.h"

std::vector<ConnectedNodes> createWPConnections(std::vector<mcpp::Coordinate> nodeSet1,
std::vector<mcpp::Coordinate> nodeSet2) {

 std::vector<ConnectedNodes> nodeConns ;
 //uses a vector of boolean values to check if each index of nodeset(s) are connected
 std::vector<bool> connected(nodeSet1.size(), false) ;
 connected[0] = true ;

for (size_t conns = 0; conns < nodeSet1.size() - 1; conns++) {
 double shortestDist = std::numeric_limits<double>::max() ;
 size_t startIdx = 0 ;
 size_t endIdx = 0 ;

for (size_t i = 0; i < nodeSet1.size(); i++) {
//Only creates connections between a connected node and a non connected one (important to get minimum spanning tree)
 if (connected[i]) {
  for (size_t j = 0; j < nodeSet2.size(); j++) {
   if (!connected[j]) {
//Uses euclidian distance to determine distance between nodes
    double distX = nodeSet2[j].x - nodeSet1[i].x ;
    double distY = nodeSet2[j].y - nodeSet1[i].y ;
    double distZ = nodeSet2[j].z - nodeSet1[i].z ;
    double dist = sqrt(distX*distX + distY*distY + distZ*distZ) ;

//Only connection with shortest distance is added
   if (dist < shortestDist) {
    shortestDist = dist ;
    startIdx = i ;
    endIdx = j ;
   }
  }
  }
 }
}

//uses waypoint connection to create ConnectedNodes object
 connected[endIdx] = true ;
 ConnectedNodes NodeConn(nodeSet1[startIdx], nodeSet2[endIdx]) ;
 //adds classes to vector that is to be returned
 nodeConns.push_back(NodeConn) ;
}

return nodeConns ;

}

//seperate function for houses as different logic is needed
std::vector<ConnectedNodes> createHouseConnections(std::vector<mcpp::Coordinate> houseNodes, 
std::vector<mcpp::Coordinate> wpNodes) {
 std::vector<ConnectedNodes> houseConns ;

for (size_t i = 0; i < houseNodes.size(); i++) {
 double shortestDist = std::numeric_limits<double>::max() ;
 size_t startIdx = 0 ;
 size_t endIdx = 0 ;

 //has no check for coords already being connected as multiple house may have to connect to the same waypoint
 for (size_t j = 0; j < wpNodes.size(); j++) {
//Also uses euclidian distance to determine distance between nodes
  double distX = houseNodes[j].x - wpNodes[i].x ;
  double distY = houseNodes[j].y - wpNodes[i].y ;
  double distZ = houseNodes[j].z - wpNodes[i].z ;
  double dist = sqrt(distX*distX + distY*distY + distZ*distZ) ;

//Only connection with shortest distance is added
   if (dist < shortestDist) {
    shortestDist = dist ;
    startIdx = i ;
    endIdx = j ;
 }
} 

//uses waypoint connection to create ConnectedNodes object
 ConnectedNodes NodeConn(houseNodes[startIdx], wpNodes[endIdx]) ;
 //adds classes to vector that is to be returned
 houseConns.push_back(NodeConn) ;
}

return houseConns ;

}