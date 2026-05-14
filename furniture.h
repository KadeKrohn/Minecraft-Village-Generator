#ifndef FURNITURE_H
#define FURNITURE_H
#include <vector>
#include <mcpp/mcpp.h>
#include "global_functions.h"
#include <iostream>


class Furniture {
    private:
        std::string type;
        int dTag;
        int height;
    public:
        mcpp::Coordinate2D bound;
        mcpp::Coordinate2D origin;
        mcpp::Coordinate2D point;
        Furniture(mcpp::Coordinate2D originPoint, std::string furnitureType, int dTag, int height);
        void ChangeLocation(mcpp::Coordinate2D originPoint);
        void CreateFurniture();
        int X();
        int Z();
        int oX();
        int oZ();
        int bX();
        int bZ();


};
#endif