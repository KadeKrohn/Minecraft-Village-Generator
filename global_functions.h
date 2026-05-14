#ifndef GLOBAL_H
#define GLOBAL_H

#include <mcpp/mcpp.h>

void SetBlockAt(int x, int y, int z, mcpp::BlockType BLOCK);
mcpp::BlockType GetBlockAt(int x, int y, int z);

#endif