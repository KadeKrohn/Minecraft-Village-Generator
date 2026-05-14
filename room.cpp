#include "room.h"
#include <iostream>
//Rets the room type
void Room::SetRoomType(int typeNumber){
    if (typeNumber == 0){
      room = KITCHEN;
    }
    else if (typeNumber == 1){
        room = LIVINGROOM;
    }
    else if (typeNumber == 2){
        room = BATHROOM;
    }
    else if (typeNumber == 3){
        room = BEDROOM;
    }
}

Room::Room(int origin_x, int origin_z, int bound_x, int bound_z, int height){
    origin = mcpp::Coordinate(origin_x, height, origin_z);
    bound = mcpp::Coordinate(bound_x, height, bound_z);
}

int Room::oX(){
    return origin.x;
}

int Room::bX(){
    return bound.x;
}

int Room::oZ(){
    return origin.z;
}

int Room::bZ(){
    return bound.z;
}

int Room::dX(){
    return doorLoc.x;
}

int Room::dZ(){
    return doorLoc.z;
}

void Room::SetDoorLoc(mcpp::Coordinate location){
    doorLoc = location;
}

void Room::SetFurnitureLocations(std::vector<Room> rooms){
    if (room == BATHROOM){
        for (int i = 0; i < 1 + rand() % 3; ++i){
            FurnitureType("toilet", rooms);
        }
        for (int i = 0; i < 1 + rand() % 2; ++i){
            FurnitureType("bathtub", rooms);
        }
        for (int i = 0; i < 1 + rand() % 2; ++i){
            FurnitureTypeWall("sink", rooms);
        }
    }
    else if (room == KITCHEN){
        FurnitureType("countertop", rooms);
        for (int i = 0; i < 1 + rand() % 2; ++i){
            FurnitureTypeWall("kitchen sink", rooms);
        }
    }
    else if (room == BEDROOM){
        for (int i = 0; i < 1 + rand() % 2; ++i){
            FurnitureType("bed", rooms);
        }
    }
    else if (room == LIVINGROOM){
        if (fabs(oX() - bX()) * fabs(oZ() - bZ()) > 60){
            FurnitureType("tv", rooms);
        }
        FurnitureType("table", rooms);
    }
}

void Room::FurnitureType(std::string furnitureType, std::vector<Room> rooms){
    std::cout << furnitureType << std::endl;
    bool valid = false;
    int dTag = rand() % 4;
    int randX = oX() + 1 + rand() % static_cast<int>(fabs(oX() - bX()) - 2);
    int randZ = oZ() + 1 + rand() % static_cast<int>(fabs(oZ() - bZ()) - 2);
    mcpp::Coordinate2D currPoint(randX, randZ);
    Furniture currFurniture(currPoint, furnitureType, dTag, origin.y);
    for (int j = 0; j < 20; ++j){
        if (ValidSpot(currFurniture, rooms) == false && valid == false){
            int randX = oX() + 1 + rand() % static_cast<int>(fabs(oX() - bX()) - 2);
            int randZ = oZ() + 1 + rand() % static_cast<int>(fabs(oZ() - bZ()) - 2);
            currPoint.x = randX;
            currPoint.z = randZ;
            currFurniture.ChangeLocation(currPoint);
        }
        else{
            valid = true;
        }
    }
    if (valid == false){
        valid = ValidSpot(currFurniture, rooms);
    }
    if (valid == false){
        std::cout << "failed" << std::endl;
    }
    else{
        std::cout << "passed" << std::endl;
        furniture.push_back(currFurniture);
    }

}

void Room::FurnitureTypeWall(std::string furnitureType, std::vector<Room> rooms){
    std::cout << furnitureType << std::endl;
    int dTag = rand() % 4;
    std::cout << dTag << std::endl;
    int randX = oX() + 1;
    int randZ = oZ() + 1;
    if (dTag == 2){
        randX = oX() + 1 + rand() % static_cast<int>(fabs(oX() - bX()) - 2);
        randZ = bZ() - 1;
    }
    else if (dTag == 0){
        randX = oX() + 1 + rand() % static_cast<int>(fabs(oX() - bX()) - 2);
        randZ = oZ() + 1;
    }
    else if (dTag == 1){
        randX = bX() - 1;
        randZ = oZ() + 1 + rand() % static_cast<int>(fabs(oZ() - bZ()) - 2);
    }
    else if (dTag == 3){
        randX = oX() + 1;
        randZ = oZ() + 1 + rand() % static_cast<int>(fabs(oZ() - bZ()) - 2);
    }
    
    mcpp::Coordinate2D currPoint(randX, randZ);
    Furniture currFurniture(currPoint, furnitureType, dTag, origin.y);
    for (int j = 0; j < 2; ++j){
        if (ValidSpot(currFurniture, rooms) == false){
            if (dTag == 2){
                randX = oX() + 1 + rand() % static_cast<int>(fabs(oX() - bX()) - 2);
            }
            else if (dTag == 0){
                randX = oX() + 1 + rand() % static_cast<int>(fabs(oX() - bX()) - 2);
            }
            else if (dTag == 1){
                randZ = oZ() + 1 + rand() % static_cast<int>(fabs(oZ() - bZ()) - 2);
            }
            else if (dTag == 3){
                randZ = oZ() + 1 + rand() % static_cast<int>(fabs(oZ() - bZ()) - 2);
            }
            currPoint.x = randX;
            currPoint.z = randZ;
            currFurniture.ChangeLocation(currPoint);
        }
    }
    if (ValidSpot(currFurniture, rooms) == false){
        std::cout << "failed" << std::endl;
    }
    else{
        std::cout << "passed" << std::endl;
        furniture.push_back(currFurniture);
    }
}

bool Room::ValidSpot(Furniture tFurniture, std::vector<Room> rooms){
    bool valid = true;
    //Check walls
    if (tFurniture.oX() <= oX()){
        valid = false;
    }
    if (tFurniture.oX() >= bX()){
        valid = false;
    }
    if (tFurniture.bX() <= oX()){
        valid = false;
    }
    if (tFurniture.bX() >= bX()){
        valid = false;
    }
    if (tFurniture.oZ() <= oZ()){
        valid = false;
    }
    if (tFurniture.oZ() >= bZ()){
        valid = false;
    }
    if (tFurniture.oZ() <= oZ()){
        valid = false;
    }
    if (tFurniture.oZ() >= bZ()){
        valid = false;
    }
    //check other furniture
    for (size_t i = 0; i < furniture.size(); ++i){
        if (valid){
            Furniture other = furniture.at(i);
            bool sideX = !(tFurniture.bX() < other.oX() || tFurniture.oX() > other.bX());
            bool sideZ = !(tFurniture.bZ() < other.oZ() || tFurniture.oZ() > other.bZ());
            if (sideX && sideZ){
                valid = false;
            }
        }
    }
    for (size_t i = 0; i < rooms.size(); ++i){
        for (int x = 0; x < 3; ++x){
            for (int z = 0; z < 3; ++z){
            if (valid){
                int dx = rooms.at(i).dX() - 1 + x;
                int dz = rooms.at(i).dZ() - 1 + z;
                if (tFurniture.oX() <= dx && tFurniture.bX() >= dx &&
                    tFurniture.oZ() <= dz && tFurniture.bZ() >= dz){
                    valid = false;
                }
            }
            }
        }
    }
    return valid;
}

void Room::GenerateRoomFloor(){
    if (room == BATHROOM){
        for (int i = 0; i <= fabs(oX() - bX()) - 2; ++i){
            for (int j = 0; j <= fabs(oZ() - bZ()) - 2; ++j){
                SetBlockAt(oX() + 1 + i, origin.y, oZ() + 1 + j, mcpp::Blocks::QUARTZ_BLOCK);
            }
        }
    }
    else if (room == KITCHEN){
        for (int i = 0; i <= fabs(oX() - bX()) - 2; ++i){
            for (int j = 0; j <= fabs(oZ() - bZ()) - 2; ++j){
                SetBlockAt(oX() + 1 + i, origin.y, oZ() + 1 + j, mcpp::Blocks::STONE);
            }
        }
    }
    else if (room == LIVINGROOM){
        for (int i = 0; i <= fabs(oX() - bX()) - 2; ++i){
            for (int j = 0; j <= fabs(oZ() - bZ()) - 2; ++j){
                SetBlockAt(oX() + 1 + i, origin.y + 1, oZ() + 1 + j, mcpp::Blocks::RED_CARPET);
            }
        }
    }
    else if (room == BEDROOM){
        for (int i = 0; i <= fabs(oX() - bX()) - 2; ++i){
            for (int j = 0; j <= fabs(oZ() - bZ()) - 2; ++j){
                SetBlockAt(oX() + 1 + i, origin.y + 1, oZ() + 1 + j, mcpp::Blocks::BLUE_CARPET);
            }
        }
    }
}



//Debug - reads enums
void Room::readEnum(){
    
    if (room == KITCHEN){
        std::cout << "Kitchen" << std::endl;
    }
    else if (room == BATHROOM){
        std::cout << "Bathroom" << std::endl;
    }
    else if (room == BEDROOM){
        std::cout << "Bedroom" << std::endl;
    }
    else if (room == LIVINGROOM){
        std::cout << "LivingRoom" << std::endl;
    }
    else{
        std::cout << "Unset" << std::endl;
    }
    std::cout << origin << " " << bound << std::endl;
}


void Room::GenerateFurniture(){
    GenerateRoomFloor();
    for (size_t i = 0; i < furniture.size(); ++i){
        furniture.at(i).CreateFurniture();
    }
}



