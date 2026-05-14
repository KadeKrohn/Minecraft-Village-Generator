#include "house.h"
#include <iostream>
House::House(mcpp::Coordinate origin, mcpp::Coordinate bound){
    this->origin = origin;
    this->bound = bound;
    rooms.push_back(Room(origin.x, origin.z, bound.x, bound.z, origin.y));
    this->height = origin.y;
    wallHeight = height + 5 + rand() % 5;
}

//These are here to decrease the length of lines
int House::oX(){
    return origin.x;
}

int House::bX(){
    return bound.x;
}

int House::oZ(){
    return origin.z;
}

int House::bZ(){
    return bound.z;
}




void House::NewRoom(){
    //Get a random amount of available cuts between 4 and 12
    int cutAmount = 4 + rand() % 9;
    for (int i = 0; i < cutAmount; ++i){
        //Choose a random side to cut and how far to cut into it
        int XZSide = rand() % 2;
        //Choose a random room to cut
        int randRC = rand() % rooms.size();
        Room currRoom = rooms.at(randRC);
        //If the cut is valid, cut, if it isn't try the other side, if both can't be cut, continue
        if (XZSide == 0){
            if (fabs(currRoom.oX() - currRoom.bX()) > 12){
                CutX(currRoom, randRC);
            }
            else if (fabs(currRoom.oZ() - currRoom.bZ()) > 12){
                CutZ(currRoom, randRC);
            }
        }
        else{
            if (fabs(currRoom.oZ() - currRoom.bZ()) > 12){
                CutZ(currRoom, randRC);
            }
            else if (fabs(currRoom.oX() - currRoom.bX()) > 12){
                CutX(currRoom, randRC);
            } 
        }
    }
    //Find rooms above 100 blocks in size and cut them until no rooms are above 100 blocks
    std::vector<int> validRooms = ValidRooms();
    while(validRooms.size() > 0){
        int randRC = rand() % validRooms.size();
        Room currRoom = rooms.at(validRooms.at(randRC));
        int XZSide = rand() % 2;
        if (XZSide == 0){
            if (fabs(currRoom.oX() - currRoom.bX()) > 12){
                CutX(currRoom, validRooms.at(randRC));
            }
            else if (fabs(currRoom.oZ() - currRoom.bZ()) > 12){
                CutZ(currRoom, validRooms.at(randRC));
            }
        }
        else{
            if (fabs(currRoom.oZ() - currRoom.bZ()) > 12){
                CutZ(currRoom, validRooms.at(randRC));
            }
            else if (fabs(currRoom.oX() - currRoom.bX()) > 12){
                CutX(currRoom, validRooms.at(randRC));
            } 
        }
        validRooms = ValidRooms();
    } 
    std::cout << rooms.size() << std::endl;

    
}
//Cuts on the X
void House::CutX(Room currRoom, int editingRoom){
    int randCut = 6 + rand() % (currRoom.bX() - currRoom.oX() - 12);
    rooms.at(editingRoom).bound.x = currRoom.oX() + randCut;
    rooms.push_back(Room(currRoom.oX() + randCut, currRoom.oZ(), currRoom.bX(), currRoom.bZ(), height));
}

//Cuts on the Z
void House::CutZ(Room currRoom, int editingRoom){
    int randCut = 6 + rand() % (currRoom.bZ() - currRoom.oZ() - 12);
    rooms.at(editingRoom).bound.z = currRoom.oZ() + randCut;
    rooms.push_back(Room(currRoom.oX(), currRoom.oZ() + randCut, currRoom.bX(), currRoom.bZ(), height));
}

//Finds rooms above 100 blocks in size (includes the walls)
std::vector<int> House::ValidRooms(){
    std::vector<int> validRooms;
    for (size_t i = 0; i < rooms.size(); ++i){
        int curr_X = fabs(rooms.at(i).oX() - rooms.at(i).bX());
        int curr_Y = fabs(rooms.at(i).oZ() - rooms.at(i).bZ());
        if (curr_X * curr_Y > 100){
            validRooms.push_back(i);
        }
    }
    return validRooms;
}

void House::setDoorLocations(){
    for (size_t i = 0; i < rooms.size(); ++i){
        //Choose a random direction
        int dTag = rand() % 4;
        std::vector<int> adjacentRooms;
        for (int j = 0; j < 4; ++j){
            //find an adjacent room, if no adjacent room choose another direction and try again
            if (adjacentRooms.size() == 0){
                adjacentRooms = FindAdjacentRooms(dTag, rooms.at(i));
                if (dTag == 3 && adjacentRooms.size() == 0){
                dTag = 0;
                }
                else if (adjacentRooms.size() == 0){
                    ++dTag;
                }
            }
        }
        //Place the door location
        if (adjacentRooms.size() > 0){
            int choice = rand() % adjacentRooms.size();
            for (size_t i = 0; i < adjacentRooms.size(); ++i){
                mcpp::Coordinate tester(0,0,0);
                if (rooms.at(adjacentRooms.at(choice)).doorLoc != tester){
                    choice = i;
                }
            }
            if (dTag == 0){
                int doorX = setDoor(rooms.at(i), rooms.at(adjacentRooms.at(choice)), dTag);
                mcpp::Coordinate doorLoc(doorX, height + 1, rooms.at(i).oZ());
                rooms.at(i).SetDoorLoc(doorLoc);
            }
            else if (dTag == 1){
                int doorX = setDoor(rooms.at(i), rooms.at(adjacentRooms.at(choice)), dTag);
                mcpp::Coordinate doorLoc(doorX, height + 1, rooms.at(i).bZ());
                rooms.at(i).SetDoorLoc(doorLoc);
            }
            else if (dTag == 2){
                int doorZ = setDoor(rooms.at(i), rooms.at(adjacentRooms.at(choice)), dTag);
                mcpp::Coordinate doorLoc(rooms.at(i).oX(), height + 1, doorZ);
                rooms.at(i).SetDoorLoc(doorLoc);
            }
            else if (dTag == 3){
                int doorZ = setDoor(rooms.at(i), rooms.at(adjacentRooms.at(choice)), dTag);
                mcpp::Coordinate doorLoc(rooms.at(i).bX(), height + 1, doorZ);
                rooms.at(i).SetDoorLoc(doorLoc);
            }
        }
        std::cout << rooms.at(i).origin << " " << rooms.at(i).bound << " " << rooms.at(i).doorLoc << std::endl;
    }
}

//Finds all adjacent rooms
std::vector<int> House::FindAdjacentRooms(int dTag, Room room){
    std::vector<int> adjacentRooms;
    for (size_t i = 0; i < rooms.size(); ++i){
        if (room.origin != rooms.at(i).origin && room.bound != rooms.at(i).bound){
            if (IsAdjacent(room, rooms.at(i), dTag)){
                adjacentRooms.push_back(i);
            }
        }
    }
    return adjacentRooms;

}
//Checks adjacency
bool House::IsAdjacent(Room roomT, Room roomO, int dTag){
    bool adjacent = false;
    if (dTag == 0){
        if (roomT.oZ() == roomO.bZ()){
            if (roomO.oX() >= roomT.oX() && roomO.oX() <= roomT.bX()){
                if (!(roomO.doorLoc.x > roomT.oX() && roomO.doorLoc.x < roomT.bX() && roomT.oZ() == roomO.doorLoc.z)){
                    adjacent = true;
                }
            }
            else if(roomO.bX() >= roomT.oX() && roomO.bX() <= roomT.bX()){
                if (!(roomO.doorLoc.x > roomT.oX() && roomO.doorLoc.x < roomT.bX() && roomT.oZ() == roomO.doorLoc.z)){
                    adjacent = true;
                }
            }
        }
    }
    else if (dTag == 1){
        if (roomT.bZ() == roomO.oZ()){
            if (roomO.oX() >= roomT.oX() && roomO.oX() <= roomT.bX()){
                if (!(roomO.dX() > roomT.oX() && roomO.dX() < roomT.bX() && roomT.bZ() == roomO.dZ())){
                    adjacent = true;
                }
            }
            else if(roomO.bX() >= roomT.oX() && roomO.bX() <= roomT.bX()){
                if (!(roomO.dX() > roomT.oX() && roomO.dX() < roomT.bX() && roomT.bZ() == roomO.dZ())){
                    adjacent = true;
                }
            }
        }
    }
    else if (dTag == 2){
        if (roomT.oX() == roomO.bX()){
            if (roomO.oZ() >= roomT.oZ() && roomO.oZ() <= roomT.bZ()){
                if (!(roomO.dZ() > roomT.oZ() && roomO.dZ() < roomT.bZ()) && roomT.oX() == roomO.dX()){
                    adjacent = true;
                }
            }
            else if(roomO.bZ() >= roomT.oZ() && roomO.bZ() <= roomT.bZ()){
                if (!(roomO.dZ() > roomT.oZ() && roomO.dZ() < roomT.bZ() && roomT.oX() == roomO.dX())){
                    adjacent = true;
                }
            }
        }
    }
    else if (dTag == 3){
        if (roomT.bX() == roomO.oX()){
            if (roomO.oZ() >= roomT.oZ() && roomO.oZ() <= roomT.bZ()){
                if (!(roomO.dZ() > roomT.oZ() && roomO.dZ() < roomT.bZ() && roomT.bX() == roomO.dX())){
                    adjacent = true;
                }
            }
            else if(roomO.bZ() >= roomT.oZ() && roomO.bZ() <= roomT.bZ()){
                if (!(roomO.dZ() > roomT.oZ() && roomO.dZ() < roomT.bZ() && roomT.bX() == roomO.dX())){
                    adjacent = true;
                }
            }
        }
    }
    
    return adjacent;
    
}

//Get the door location depeneding on the ranges in between rooms
int House::setDoor(Room roomT, Room roomO, int dTag){
    int door = 0;
    if (dTag == 0 || dTag == 1){
        if (roomO.oX() >= roomT.oX() && roomO.oX() <= roomT.bX()){
            if (fabs(roomO.oX() - roomT.bX()) > roomO.oX() - roomO.bX()){
                door = roomO.oX() + 1 + rand() % static_cast<int>(fabs(roomO.oX() - roomO.bX()) - 2);
            }
            else{
                door = roomT.oX() + 1 + rand() % static_cast<int>(fabs(roomO.oX() - roomT.bX()) - 2);
            }
        }
        else if(roomO.bX() >= roomT.oX() && roomO.bX() <= roomT.bX()){
            if (fabs(roomO.bX() - roomT.oX()) > roomO.bX() - roomO.oX()){
               door = roomO.bX() - 1 - rand() % static_cast<int>(fabs(roomO.bX() - roomO.oX()) - 2);
            }
            else{
               door = roomT.bX() - 1 - rand() % static_cast<int>(fabs(roomO.bX() - roomT.oX()) - 2);
            }
        }
    }
    else{
        if (roomO.oZ() >= roomT.oZ() && roomO.oZ() <= roomT.bZ()){
            if (fabs(roomO.oZ() - roomT.bZ()) > roomO.oZ() - roomO.bZ()){
                door = roomO.oZ() + 1 + rand() % static_cast<int>(fabs(roomO.oZ() - roomO.bZ()) - 2);
            }
            else{
                door = roomT.oZ() + 1 + rand() % static_cast<int>(fabs(roomO.oZ() - roomT.bZ()) - 2);
            }
        }
        else if(roomO.bZ() >= roomT.oZ() && roomO.bZ() <= roomT.bZ()){
             if (fabs(roomO.bZ() - roomT.oZ()) > roomO.bZ() - roomO.oZ()){
               door = roomO.bZ() - 1 - rand() % static_cast<int>(fabs(roomO.bZ() - roomO.oZ()) - 2);
            }
            else{
               door = roomT.bZ() - 1 - rand() % static_cast<int>(fabs(roomO.bZ() - roomT.oZ()) - 2);
            }
        }
    }
    return door;
}

mcpp::Coordinate House::FindFrontDoor(int avgX, int avgZ){
    //Finds the smallest distance between sides and the middle

    int maxZ = PythagorasTheorem(fabs(avgZ - bZ()), fabs(avgX - bX()));
    int minZ = PythagorasTheorem(fabs(avgZ - oZ()), fabs(avgX - oX()));
    int maxX = PythagorasTheorem(fabs(avgX - bX()), fabs(avgZ - oZ()));
    int minX = PythagorasTheorem(fabs(avgX - oX()), fabs(avgZ - bZ()));

    int minDist = std::min({maxZ, minZ, maxX, minX});
    bool blockaded = false;
    //Finds a random location on the wall that isn't obstructed by a room's wall
    if (maxZ == minDist){
        int door = oX() + 1 + rand() % static_cast<int>(fabs(oX() - bX()) - 2);
        for (size_t i = 0; i < rooms.size(); ++i){
            if (door == rooms.at(i).oX() && bZ() == rooms.at(i).bZ()){
                blockaded = true;
            }
        }
        if (blockaded){
            ++door;
        }
        entrance = mcpp::Coordinate(door, height + 1, bZ());
        doorD = 3;
    }
    else if (minZ == minDist){
        int door = oX() + 1 + rand() % static_cast<int>(fabs(oX() - bX()) - 2);
        for (size_t i = 0; i < rooms.size(); ++i){
            if (door == rooms.at(i).oX() && oZ() == rooms.at(i).oZ()){
                blockaded = true;
            }
        }
        if (blockaded){
            ++door;
        }
        entrance = mcpp::Coordinate(door, height + 1, oZ());
        doorD = 2;
    }
    else if (maxX == minDist){
        int door = oZ() + 1 + rand() % static_cast<int>(fabs(oZ() - bZ()) - 2);
        for (size_t i = 0; i < rooms.size(); ++i){
            if (door == rooms.at(i).oZ() && bX() == rooms.at(i).bX()){
                blockaded = true;
            }
        }
        if (blockaded){
            ++door;
        }
        entrance = mcpp::Coordinate(oX(), height + 1, door);
        doorD = 0;
    }
    else if (minX == minDist){
        int door = oZ() + 1 + rand() % static_cast<int>(fabs(oZ() - bZ()) - 2);
        for (size_t i = 0; i < rooms.size(); ++i){
            if (door == rooms.at(i).oZ() && oX() == rooms.at(i).oX()){
                blockaded = true;
            }
        }
        if (blockaded){
            ++door;
        }
        entrance = mcpp::Coordinate(bX(), height + 1, door);
        doorD = 1;
    }
    return entrance;
}




//Pythagoras Theorem is used to find the closest side
int House::PythagorasTheorem(int a, int b){
    double c = std::pow(a, 2) + std::pow(b, 2);
    c = std::sqrt(c);
    return static_cast<int>(std::floor(c));
}

void House::CreateInterior(){
    for (size_t i = 0; i < rooms.size(); ++i){
        rooms.at(i).SetFurnitureLocations(rooms);
    }
}

//Sets the room types of individual rooms of the house randomly
void House::SetRoomTypes(){
    for (size_t i = 0; i < rooms.size(); ++i){
        int roomNumber = rand() % 4;
        if (i < 4){
            rooms.at(i).SetRoomType(i);
        }
        else{
            rooms.at(i).SetRoomType(roomNumber);
        }
    }
}



void House::GenerateHouse(){
    //Generate the floor
    mcpp::MinecraftConnection mc ;
    if (fabs(bound.x - origin.x) != 0 && fabs(bound.z - origin.z) != 0){
        mc.setBlocks({oX(), height, oZ()}, {bX(), height, bZ()}, mcpp::Blocks::OAK_WOOD_PLANK);
        std::cout << fabs(height - wallHeight) << std::endl;
        
        mc.setBlocks({bX(), height, oZ()}, {oX(), wallHeight, oZ()}, mcpp::Blocks::OAK_WOOD_PLANK);
        mc.setBlocks({bX(), height, bZ()}, {oX(), wallHeight, bZ()}, mcpp::Blocks::OAK_WOOD_PLANK);
        mc.setBlocks({oX(), height, oZ()}, {oX(), wallHeight, bZ()}, mcpp::Blocks::OAK_WOOD_PLANK);
        mc.setBlocks({bX(), height, oZ()}, {bX(), wallHeight, bZ()}, mcpp::Blocks::OAK_WOOD_PLANK);
    
    //generate inner walls

        for (size_t i = 0; i < rooms.size(); ++i){
            mcpp::Coordinate currBlock(rooms.at(i).origin.x + 1, height + 1, rooms.at(i).origin.z);
            if (mc.getBlock(currBlock) != mcpp::Blocks::OAK_WOOD_PLANK){
                for (int j = 0; j <= fabs(rooms.at(i).bound.x - rooms.at(i).origin.x); ++j){
                    for (int k = 0; k <= fabs(height - wallHeight); ++k){
                        SetBlockAt(rooms.at(i).oX() + j, height + k, rooms.at(i).oZ(), mcpp::Blocks::OAK_WOOD_PLANK);
                    }
                }
                }

            currBlock = mcpp::Coordinate(rooms.at(i).origin.x, height + 1, rooms.at(i).origin.z + 1);
            if (mc.getBlock(currBlock) != mcpp::Blocks::OAK_WOOD_PLANK){
                for (int j = 0; j <= fabs(rooms.at(i).bound.z - rooms.at(i).origin.z); ++j){
                    for (int k = 0; k <= fabs(height - wallHeight); ++k){
                        SetBlockAt(rooms.at(i).oX(), height + k, rooms.at(i).oZ() + j, mcpp::Blocks::OAK_WOOD_PLANK);
                    }
                }
            }
        }
    }
    //generate roof
    mc.setBlocks({oX(), wallHeight + 1, oZ()}, {bX(), wallHeight + 1, bZ()}, mcpp::Blocks::OAK_WOOD_PLANK);
}

//Places down all the doors for each room and the entrance
void House::PlaceDoors(){
    mcpp::MinecraftConnection mc ;
    if (fabs(bound.x - origin.x) != 0 && fabs(bound.z - origin.z) != 0){
        for (size_t i = 0; i < rooms.size(); ++i){
            SetBlockAt(entrance.x, entrance.y + 1, entrance.z, mcpp::BlockType(64, 8 + uint8_t(doorD)));
            SetBlockAt(entrance.x, entrance.y, entrance.z, mcpp::BlockType(64, 0 + uint8_t(doorD)));
        }
    }
    SetBlockAt(entrance.x, entrance.y + 1, entrance.z, mcpp::BlockType(64, 8 + uint8_t(doorD)));
    SetBlockAt(entrance.x, entrance.y, entrance.z, mcpp::BlockType(64, 0 + uint8_t(doorD)));
}

//Tells the rooms to generate their interiors
void House::GenerateInterior(){
    for (size_t i = 0; i < rooms.size(); ++i){
        rooms.at(i).readEnum();
        rooms.at(i).GenerateFurniture();
    }
}