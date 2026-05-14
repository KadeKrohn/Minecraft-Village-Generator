#include "furniture.h"

Furniture::Furniture(mcpp::Coordinate2D originPoint, std::string furnitureType, int dTag, int height){
    type = furnitureType;
    this->dTag = dTag;
    this->height = height + 1;
    point = originPoint;
    ChangeLocation(point);
}
//Creates the bounds of the furniture
void Furniture::ChangeLocation(mcpp::Coordinate2D originPoint){
    origin = originPoint;
    bound = originPoint;
    point = originPoint;
    //No change in points is needed for Toilet, Sink and Kitchen Sink
    if (type == "bathtub"){
        if (dTag == 0 || dTag == 1){
            origin.x -= 1;
            origin.z -= 1;
            bound.z += 1;
        }  
        else{
            origin.x -= 1;
            origin.z -= 1;
            bound.x += 1;
        }
    }
    else if (type == "countertop"){
        if (dTag == 0 || dTag == 1){
            origin.x -= 1;
            origin.z -= 1;
            bound.x += 2;
            bound.z += 1;
        }
        else{
            origin.x -= 1;
            origin.z -= 1;
            bound.x += 1;
            bound.z += 2;
        }
    }
    else if (type == "bed"){
        if (dTag == 0 || dTag == 2){
            origin.x -= 1;
            origin.z -= 1;
        }
        else if (dTag == 1){
            origin.z -= 1;
            bound.x += 1;
        }
        else if (dTag == 3){
            origin.x -=1;
            bound.z += 1;
        }

    }
    else if (type == "tv"){
        if (dTag == 0 || dTag == 1){
            origin.z -= 1;
            bound.x += 3;
            bound.z += 2;
        }
        else if (dTag == 2 || dTag == 3){
            origin.x -= 1;
            bound.x += 2;
            bound.z += 3;
        }
    }

}

int Furniture::X(){
    return point.x;
}

int Furniture::Z(){
    return point.z;
}

int Furniture::oX(){
    return origin.x;
}

int Furniture::oZ(){
    return origin.z;
}

int Furniture::bX(){
    return bound.x;
}

int Furniture::bZ(){
    return bound.z;
}
//Generates the furniture
void Furniture::CreateFurniture(){
    mcpp::MinecraftConnection mc;
    std::cout << origin << " " << bound << " " << point << " " << dTag << std::endl;
    if (type == "toilet"){
        SetBlockAt(X(), height, Z(), mcpp::BlockType(118, 1));
        SetBlockAt(X(), height + 1, Z(), mcpp::BlockType(167, 4 + uint8_t(dTag)));
    }
    if (type == "sink"){
        SetBlockAt(X(), height, Z(), mcpp::BlockType(154));
        SetBlockAt(X(), height + 1, Z(), mcpp::BlockType(131, uint8_t(dTag)));
    }
    if (type == "kitchen sink"){
        SetBlockAt(X(), height, Z(), mcpp::BlockType(118, 1));
        SetBlockAt(X(), height + 1, Z(), mcpp::BlockType(131, uint8_t(dTag)));
    }
    if (type == "table"){
        SetBlockAt(X(), height, Z(), mcpp::BlockType(85));
        SetBlockAt(X(), height + 1, Z(), mcpp::BlockType(72));
    }
    if (type == "bathtub"){
        if (dTag == 0 || dTag == 1){
            SetBlockAt(X(), height, Z(), mcpp::BlockType(156, 0));
            SetBlockAt(X(), height, Z() + 1, mcpp::BlockType(156, 2));
            SetBlockAt(X() - 1, height, Z() + 1, mcpp::BlockType(156, 2));
            SetBlockAt(X() - 1, height, Z() - 1, mcpp::BlockType(156, 3));
            SetBlockAt(X(), height, Z() - 1, mcpp::BlockType(156, 3));
            SetBlockAt(X() - 1, height, Z(), mcpp::BlockType(156, 1));
        }
        else{
            SetBlockAt(X(), height, Z(), mcpp::BlockType(156, 2));
            SetBlockAt(X() + 1, height, Z(), mcpp::BlockType(156, 0));
            SetBlockAt(X() + 1, height, Z() - 1, mcpp::BlockType(156, 0));
            SetBlockAt(X() - 1, height, Z(), mcpp::BlockType(156, 1));
            SetBlockAt(X() - 1, height, Z() - 1, mcpp::BlockType(156, 1));
            SetBlockAt(X(), height, Z() - 1, mcpp::BlockType(156, 3));
        }

    }
    if (type == "countertop"){
        int xAxis = 0;
        int zAxis = 0;
        if (dTag == 0 || dTag == 1){
            xAxis = 3;
            zAxis = 2;
        }
        else{
            xAxis = 2;
            zAxis = 3;
        }
        for (int i = 0; i < xAxis; ++i){
            for (int j = 0; j < zAxis; ++j){
                SetBlockAt(X() - 1 + i, height, Z() - 1 + j, mcpp::Blocks::QUARTZ_BLOCK);
                SetBlockAt(X() - 1 + i, height + 1, Z() - 1 + j, mcpp::Blocks::QUARTZ_SLAB);
            }
        }
    }
    if (type == "bed"){
        if (dTag == 0){
            SetBlockAt(X(), height, Z(), mcpp::BlockType(26, 8));
            SetBlockAt(X(), height, Z() - 1, mcpp::BlockType(26, 0));
            SetBlockAt(X() - 1, height, Z(), mcpp::BlockType(54, 0));
        }
        else if (dTag == 1){
            SetBlockAt(X(), height, Z() - 1, mcpp::BlockType(26, 10));
            SetBlockAt(X(), height, Z(), mcpp::BlockType(26, 2));
            SetBlockAt(X() + 1, height, Z() - 1, mcpp::BlockType(54, 3));
        }
        else if (dTag == 2){
            SetBlockAt(X(), height, Z(), mcpp::BlockType(26, 11));
            SetBlockAt(X() - 1, height, Z(), mcpp::BlockType(26, 3));
            SetBlockAt(X(), height, Z() - 1, mcpp::BlockType(54, 4));
        }
        else if (dTag == 3){
            SetBlockAt(X() - 1, height, Z(), mcpp::BlockType(26, 9));
            SetBlockAt(X(), height, Z(), mcpp::BlockType(26, 1));
            SetBlockAt(X() - 1, height, Z() + 1, mcpp::BlockType(54, 5));
        }
    }
    if (type == "tv"){
        if (dTag == 0){
            SetBlockAt(X(), height + 1, Z(), mcpp::Blocks::BLACK_WOOL);
            SetBlockAt(X(), height + 1, Z() + 1, mcpp::Blocks::BLACK_WOOL);
            SetBlockAt(X(), height, Z(), mcpp::BlockType(47));
            SetBlockAt(X(), height, Z() + 1, mcpp::BlockType(47));
            SetBlockAt(X() + 1, height, Z(), mcpp::BlockType(96, 7));
            SetBlockAt(X() + 1, height, Z() + 1, mcpp::BlockType(96, 7));
            SetBlockAt(X(), height, Z() - 1, mcpp::BlockType(96, 4));
            SetBlockAt(X(), height, Z() + 2, mcpp::BlockType(96, 5));
            SetBlockAt(X(), height + 1, Z() - 1, mcpp::BlockType(96, 4));
            SetBlockAt(X(), height + 1, Z() + 2, mcpp::BlockType(96, 5));
            SetBlockAt(X(), height + 2, Z(), mcpp::BlockType(96));
            SetBlockAt(X(), height + 2, Z() + 1, mcpp::BlockType(96));
            SetBlockAt(X() + 3, height, Z(), mcpp::BlockType(53, 0));
            SetBlockAt(X() + 3, height, Z() + 1, mcpp::BlockType(53, 0)); 
        }
        else if (dTag == 1){
            SetBlockAt(X() + 3, height + 1, Z(), mcpp::Blocks::BLACK_WOOL);
            SetBlockAt(X() + 3, height + 1, Z() + 1, mcpp::Blocks::BLACK_WOOL);
            SetBlockAt(X() + 3, height, Z(), mcpp::BlockType(47));
            SetBlockAt(X() + 3, height, Z() + 1, mcpp::BlockType(47));
            SetBlockAt(X() + 2, height, Z(), mcpp::BlockType(96, 6));
            SetBlockAt(X() + 2, height, Z() + 1, mcpp::BlockType(96, 6));
            SetBlockAt(X() + 3, height, Z() - 1, mcpp::BlockType(96, 4));
            SetBlockAt(X() + 3, height, Z() + 2, mcpp::BlockType(96, 5));
            SetBlockAt(X() + 3, height + 1, Z() - 1, mcpp::BlockType(96, 4));
            SetBlockAt(X() + 3, height + 1, Z() + 2, mcpp::BlockType(96, 5));
            SetBlockAt(X() + 3, height + 2, Z(), mcpp::BlockType(96));
            SetBlockAt(X() + 3, height + 2, Z() + 1, mcpp::BlockType(96));
            SetBlockAt(X(), height, Z(), mcpp::BlockType(53, 1));
            SetBlockAt(X(), height, Z() + 1, mcpp::BlockType(53, 1));
        }
        else if (dTag == 2){
            SetBlockAt(X(), height + 1, Z(), mcpp::Blocks::BLACK_WOOL);
            SetBlockAt(X() + 1, height + 1, Z(), mcpp::Blocks::BLACK_WOOL);
            SetBlockAt(X(), height, Z(), mcpp::BlockType(47));
            SetBlockAt(X() + 1, height, Z(), mcpp::BlockType(47));
            SetBlockAt(X(), height, Z() + 1, mcpp::BlockType(96, 5));
            SetBlockAt(X() + 1, height, Z() + 1, mcpp::BlockType(96, 5));
            SetBlockAt(X() - 1, height, Z(), mcpp::BlockType(96, 6));
            SetBlockAt(X() + 2, height, Z(), mcpp::BlockType(96, 7));
            SetBlockAt(X() - 1, height + 1, Z(), mcpp::BlockType(96, 6));
            SetBlockAt(X() + 2, height + 1, Z(), mcpp::BlockType(96, 7));
            SetBlockAt(X(), height + 2, Z(), mcpp::BlockType(96));
            SetBlockAt(X() + 1, height + 2, Z(), mcpp::BlockType(96));
            SetBlockAt(X(), height, Z() + 3, mcpp::BlockType(53, 2));
            SetBlockAt(X() + 1, height, Z() + 3, mcpp::BlockType(53, 2));
        }
        else if (dTag == 3){
            SetBlockAt(X(), height + 1, Z() + 3, mcpp::Blocks::BLACK_WOOL);
            SetBlockAt(X() + 1, height + 1, Z() + 3, mcpp::Blocks::BLACK_WOOL);
            SetBlockAt(X(), height, Z() + 3, mcpp::BlockType(47));
            SetBlockAt(X() + 1, height, Z() + 3, mcpp::BlockType(47));
            SetBlockAt(X(), height, Z() + 2, mcpp::BlockType(96, 4));
            SetBlockAt(X() + 1, height, Z() + 2, mcpp::BlockType(96, 4));
            SetBlockAt(X() - 1, height, Z() + 3, mcpp::BlockType(96, 6));
            SetBlockAt(X() + 2, height, Z() + 3, mcpp::BlockType(96, 7));
            SetBlockAt(X() - 1, height + 1, Z() + 3, mcpp::BlockType(96, 6));
            SetBlockAt(X() + 2, height + 1, Z() + 3, mcpp::BlockType(96, 7));
            SetBlockAt(X(), height + 2, Z() + 3, mcpp::BlockType(96));
            SetBlockAt(X() + 1, height + 2, Z() + 3, mcpp::BlockType(96));
            SetBlockAt(X(), height, Z(), mcpp::BlockType(53, 3));
            SetBlockAt(X() + 1, height, Z(), mcpp::BlockType(53, 3));
        }
    }
}
