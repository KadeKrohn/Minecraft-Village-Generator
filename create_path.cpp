#include "create_path.h"

//Helper function for bfs that gets neighbouring coordinates
mcpp::Coordinate* getAdjacent(mcpp::Coordinate coord, mcpp::Coordinate goal, 
int& coords) {
//uses pointer to coord object and int refernce integer to avoid using stl conatiners
mcpp::Coordinate* adjCoords = new mcpp::Coordinate[8] ;
coords = 0 ;

adjCoords[coords++] = mcpp::Coordinate(coord.x + 1, coord.y, coord.z + 1) ;
adjCoords[coords++] = mcpp::Coordinate(coord.x + 1, coord.y, coord.z - 1) ;
adjCoords[coords++] = mcpp::Coordinate(coord.x + 1, coord.y, coord.z) ;
adjCoords[coords++] = mcpp::Coordinate(coord.x - 1, coord.y, coord.z) ;
adjCoords[coords++] = mcpp::Coordinate(coord.x - 1, coord.y, coord.z + 1) ;
adjCoords[coords++] = mcpp::Coordinate(coord.x, coord.y, coord.z + 1) ;
adjCoords[coords++] = mcpp::Coordinate(coord.x - 1, coord.y, coord.z - 1) ;
adjCoords[coords++] = mcpp::Coordinate(coord.x, coord.y, coord.z - 1) ;

 return adjCoords ;
}

void createPath(ConnectedNodes connection) {
 mcpp::MinecraftConnection mc ;

 mcpp::Coordinate start = connection.startNode - mcpp::Coordinate(0, 0, 1) ;
 mcpp::Coordinate goal = connection.endNode ;

 mcpp::Coordinate* currentCoord = nullptr ;
 Node* goalNode = nullptr ;

 mcpp::Coordinate above = mcpp::Coordinate(0, 1, 0) ;
 mcpp::Coordinate below = mcpp::Coordinate(0, -1, 0) ;
 int searches = 0 ;

 mcpp::Coordinate* check = nullptr ;
 mcpp::Coordinate* closest = nullptr ;
 double shortestDist = std::numeric_limits<double>::max() ;
 double dist = 0 ;
 double x = 0 ;
 double y = 0 ;
 double z = 0 ;

 //custom queue object to allow for bfs searching
 Queue ToExplore ;
 //custom linked list object to ensure path is retracable when it is being placed
 LinkedList Visited ;

 //bfs starts at starting node of node connection
 mcpp::Coordinate* startCoord = new mcpp::Coordinate(start) ;
 ToExplore.enqueue(startCoord) ;
 Visited.add(startCoord) ;

 //bfs will go until there is nothing more to search, goal is found or too many searches are done
 while (!ToExplore.isEmpty() && goalNode == nullptr && searches < 1000) {

  //Loop to that sets bfs to always create a frontier off of the coord closest to goal (for speed reasons)
  while (!ToExplore.isEmpty()) {
   check = ToExplore.dequeue() ;

   mcpp::Coordinate2D fixH = mcpp::Coordinate2D(check->x, check->z) ;
   int fixedH = mc.getHeight(fixH) ;

   //only considers walkable frontiers
   if (abs(fixedH - check->y) < 2){
   check->y = fixedH ;

   x = goal.x - check->x ;
   y = goal.y - check->y ;
   z = goal.z - check->z ;
   dist = sqrt(x*x + y*y + z*z) ;

   if (dist < shortestDist) {
    shortestDist = dist ;
    closest = check ;
   }
  }
 }

  currentCoord = closest ;
  searches++ ;
  check = nullptr ;
  closest = nullptr ;
  shortestDist = std::numeric_limits<double>::max() ;

  /* Print line used for testing
  *std::cout << "Frontier: " << *currentCoord << std::endl ;
  */
 std::cout << "Frontier: " << *currentCoord << std::endl ;

  bool isGoal = (currentCoord->x == goal.x && 
   currentCoord->y == goal.y && 
   currentCoord->z == goal.z) ;
        
  if (isGoal) {
   goalNode = Visited.getNode(currentCoord) ;
  }
        
  if (goalNode == nullptr) {
  int coords = 0 ;
   mcpp::Coordinate* adjacent = getAdjacent(*currentCoord, goal, coords) ;
            
   for (int i = 0; i < coords; i++) {
    bool notVisited = !Visited.contains(&adjacent[i]) ;
                
   if (notVisited) {
   //checks if current coord is suitable for player traversal
    bool isWalkable = false ;
    mcpp::BlockType blockAbove = mc.getBlock(adjacent[i] + above) ;
    mcpp::BlockType blockBelow = mc.getBlock(adjacent[i] + below) ;
    isWalkable = (blockAbove.id == 0 && blockBelow.id != 0) ;

   if (!isWalkable) {                        
    mcpp::Coordinate2D findH = mcpp::Coordinate2D(adjacent[i].x, adjacent[i].z) ;
    int correctedH = mc.getHeight(findH) ;
   if (abs(correctedH - adjacent[i].y) < 1) {
    adjacent[i].y = correctedH ;
    isWalkable = true ;
   }
  }
    
  //establishes link and adds coord to queue if coord is valid
   if (isWalkable) {
    mcpp::Coordinate* newCoord = new mcpp::Coordinate(adjacent[i]) ;
    Visited.add(newCoord) ;
                        
    Node* newNode = Visited.getNode(newCoord) ;
    Node* currentNode = Visited.getNode(currentCoord) ;
   if (newNode && currentNode) {
    newNode->prev = currentNode ;
   }
                        
    ToExplore.enqueue(newCoord) ;
    }
   }
  }
  delete[] adjacent ;

 }
}

 //places gravel path from bfs pathfinding
 LinkedList path ;

 if (goalNode != nullptr) {
  Node* curr = goalNode ;
  while (curr != nullptr) {
   SetBlockAt(curr->data->x+1, curr->data->y, curr->data->z, mcpp::BlockType(13)) ;
   SetBlockAt(curr->data->x, curr->data->y, curr->data->z, mcpp::BlockType(13)) ;
   SetBlockAt(curr->data->x-1, curr->data->y, curr->data->z, mcpp::BlockType(13)) ;
   path.add(curr->data) ;
   curr = curr->prev ;
  }
  std::cout << "Path Created!" << std::endl ;
  } else {
   std::cout << "Can't Create Path! (no possible path)" << std::endl ;
  }

 path.clear() ;
}