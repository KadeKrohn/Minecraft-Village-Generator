#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <mcpp/mcpp.h>

int main() {
    std::ifstream inFile("env.input");
    if (!inFile) {
        std::cerr << "File not found.\n";
        return 1;
    }

    int rows, cols;
    inFile >> cols >> rows;        // reads: 5 6
    std::vector<std::string> grid(rows);

    for (int i = 0; i < rows; ++i)
        inFile >> grid[i];         // reads each line like "xxxxxx", "x....x", etc.


    // verify contents

    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
            std::cout << grid[i][j];
        }
        std::cout << "\n";
    }

    mcpp::MinecraftConnection mc;

    int x = 400;
    int y = 75;
    int z = 400;

    mcpp::Coordinate coord(x, y, z);
    //mcpp::MinecraftConnection Coordinate getPlayerPosition () const;

    for (x = 400; x < cols + 400; x++) {
        for (z = 400; z < rows + 400; z++) {
            mcpp::Coordinate coord(x, y, z);
            if (grid[x - 400][z - 400] == 'x') {
                mc.setBlock(coord, mcpp::Blocks::BRICKS);
            } else {
                mc.setBlock(coord, mcpp::Blocks::STONE);
            }
        }
    }
    

    

} 
