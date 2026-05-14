#include "get_adjacent.h"

std::vector<mcpp::Coordinate> getAdjacent(mcpp::Coordinate coord, mcpp::Coordinate goal) {
    std::vector<mcpp::Coordinate> adjacent ;
    
    if (coord.x < goal.x) {
        if (coord.z < goal.z) {
            adjacent.push_back(mcpp::Coordinate(coord.x + 1, coord.y, coord.z + 1)) ;
        }
        else if (coord.z > goal.z) {
            adjacent.push_back(mcpp::Coordinate(coord.x + 1, coord.y, coord.z - 1)) ;
        }

        adjacent.push_back(mcpp::Coordinate(coord.x + 1, coord.y, coord.z)) ;
    }
    else if (coord.x > goal.x) {
        adjacent.push_back(mcpp::Coordinate(coord.x - 1, coord.y, coord.z)) ;
    }

    if (coord.z < goal.z) {
        if (coord.x > goal.x) {
            adjacent.push_back(mcpp::Coordinate(coord.x - 1, coord.y, coord.z + 1)) ;
        }

        adjacent.push_back(mcpp::Coordinate(coord.x, coord.y, coord.z + 1)) ;
    }
    else if (coord.z > goal.z) {
        if (coord.x > goal.x) {
            adjacent.push_back(mcpp::Coordinate(coord.x - 1, coord.y, coord.z - 1)) ;
        }

        adjacent.push_back(mcpp::Coordinate(coord.x, coord.y, coord.z - 1)) ;
    }

    return adjacent ;
}