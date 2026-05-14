#ifndef HOUSE_H 
#define HOUSE_H 


#include "room.h"
#include <vector>
#include <mcpp/mcpp.h>
#include "global_functions.h"
// #include <block.h>
#include <cmath>
#include <cstdlib>
#include <algorithm>

class House {
    private:
        mcpp::Coordinate origin;
        mcpp::Coordinate bound;
        std::vector<Room> rooms;
        int height;
        int wallHeight;
        mcpp::Coordinate entrance;
        int doorD;

    public:
        House(mcpp::Coordinate origin, mcpp::Coordinate bound);
        int oX();
        int oZ();
        int bX();
        int bZ();
        void NewRoom();
        void CutX(Room currRoom, int editingRoom);
        void CutZ(Room currRoom, int editingRoom);
        std::vector<int> ValidRooms();
        void setDoorLocations();
        std::vector<int> FindAdjacentRooms(int dTag, Room room);
        bool IsAdjacent(Room roomT, Room roomO, int dTag);
        int setDoor(Room roomT, Room roomO, int dTag);
        mcpp::Coordinate FindFrontDoor(int avgX, int avgZ);
        int PythagorasTheorem(int a, int b);
        void CreateInterior();
        void SetRoomTypes();
        void GenerateHouse();
        void PlaceDoors();
        void GenerateInterior();
};




#endif