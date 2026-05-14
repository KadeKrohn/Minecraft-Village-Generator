#include "global_functions.h"


void SetBlockAt(int x, int y, int z, mcpp::BlockType BLOCK){
    mcpp::MinecraftConnection mc ;

    mcpp::Coordinate* BlockSet = new mcpp::Coordinate(x, y, z);
    mc.setBlock(*BlockSet, BLOCK);
    delete BlockSet;
}

mcpp::BlockType GetBlockAt(int x, int y, int z){
    mcpp::MinecraftConnection mc ;

    mcpp::Coordinate* BlockSet = new mcpp::Coordinate(x, y, z);
    return mc.getBlock(*BlockSet);
    delete BlockSet;
}