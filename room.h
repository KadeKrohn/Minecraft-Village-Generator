#ifndef ROOM_H
#define ROOM_H

#include <mcpp/mcpp.h>
#include "global_functions.h"
#include <cmath>
#include "furniture.h"


class Room {
    private:
        enum RoomType {
            KITCHEN,
            LIVINGROOM,
            BATHROOM,
            BEDROOM
        };
        RoomType room;
  
    public:
        mcpp::Coordinate origin;
        mcpp::Coordinate bound;
        mcpp::Coordinate doorLoc;
        std::vector<Furniture> furniture;
        void SetRoomType(int typeNumber);
        Room(int origin_x, int origin_z, int bound_x, int bound_z, int height);
        int oX();
        int bX();
        int oZ();
        int bZ();
        int dX();
        int dZ();
        void SetDoorLoc(mcpp::Coordinate location);
        void SetFurnitureLocations(std::vector<Room> rooms);
        void FurnitureType(std::string furnitureType, std::vector<Room> rooms);
        void FurnitureTypeWall(std::string furnitureType, std::vector<Room> rooms);
        bool ValidSpot(Furniture tFurniture, std::vector<Room> rooms);
        void GenerateRoomFloor();
        void readEnum();
        void GenerateFurniture();

    
};

#endif