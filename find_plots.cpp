#include "find_plots.h"
#include "task_a.h"    // for is_wood(), is_leaves(), global mc

mcpp::MinecraftConnection mc;  // keep here if find_plots owns mc — otherwise move to task_a.cpp

#define lowest_y -64
#define highest_y 384
#define initial_size 14
#define max_plot_size 20
#define plots_max 1000

//! Globals used by other task_a functions
extern int player_x;
extern int player_y;
extern int player_z;
extern int border_size;
extern int Seed;
extern bool test_mode;
extern int map_size;
extern int map_max_y;
extern int map_min_y;

std::vector<Plot> find_plots(int X, int Z, int size, int border, int seed, bool mode) {
    std::vector<Plot> plots;
    player_x = X;
    player_z = Z;
    border_size = border;
    Seed = seed;
    test_mode = mode;

    mcpp::Coordinate2D player_coord(X, Z);
    player_y = mc.getHeight(player_coord);

    int plot_border = border_size;
    map_size = size;

    srand(seed); // seed the PRNG

    int plot_size_x = initial_size;
    int plot_size_z = initial_size;

    double water;
    int max_y, min_y;
    int plots_min = map_size / 50;
    int plot_successful = 0;
    int plot_attempts = 0;

    mcpp::Coordinate entrance(0, 0, 0);
    mcpp::Coordinate loc1((X - (size / 2)), lowest_y, (Z - (size / 2)));
    mcpp::Coordinate loc2((X + (size / 2) + 1), highest_y, (Z + (size / 2) + 1));

    mcpp::Chunk chunk = mc.getBlocks(loc1, loc2); //creates chunk of map

    bool max_plots = false;
    int chunkX = loc2.x - loc1.x;
    int chunkY = loc2.y - loc1.y;
    int chunkZ = loc2.z - loc1.z;

    for (int rndm_z = (Z - (size / 2)); rndm_z <= (Z + (size / 2)) - 5 && !max_plots; rndm_z += 5) {
        for (int rndm_x = (X - (size / 2)); rndm_x <= (X + (size / 2)) - 5; rndm_x += 5) {

            if (max_plots) break;

            water = 0.0;
            max_y = lowest_y;
            min_y = highest_y;
            bool heightFound;

            for (int px = rndm_x; px < rndm_x + plot_size_x; px++) {
                for (int pz = rndm_z; pz < rndm_z + plot_size_z; pz++) {
                    heightFound = false;
                    for (int py = loc2.y; py >= loc1.y; py--) {
                        int lx = px - loc1.x;
                        int ly = py - loc1.y;
                        int lz = pz - loc1.z;

                        if (lx >= 0 && ly >= 0 && lz >= 0 &&
                            lx <= chunkX && ly <= chunkY && lz <= chunkZ) {

                            mcpp::BlockType block = chunk.get(lx, ly, lz);

                            if (block != mcpp::Blocks::AIR && !(heightFound)) {
                                if (block == mcpp::Blocks::STILL_WATER || block == mcpp::Blocks::FLOWING_WATER){
                                    water += 1.0;
                                } else if (is_wood(block) || is_leaves(block)) {
                                    mc.setBlock({px, py, pz}, mcpp::Blocks::AIR);
                                }

                                if (py > max_y) max_y = py;
                                if (py < min_y) min_y = py;

                                heightFound = true;
                            }
                        }
                    }
                }
            }

            bool intersects = false;
            for (size_t i = 0; i < plots.size(); i++) {
                if ((rndm_x - (plot_size_x / 2) - plot_border <= plots[i].bound.x) &&
                    (rndm_x + (plot_size_x / 2) + plot_border >= plots[i].origin.x) &&
                    (rndm_z - (plot_size_z / 2) - plot_border <= plots[i].bound.z) &&
                    (rndm_z + (plot_size_z / 2) + plot_border >= plots[i].origin.z))
                {
                    intersects = true;
                }
            }

            double area = (plot_size_x + plot_border) * (plot_size_z + plot_border);
            water /= area;

            if ((water <= 0.15) && ((max_y - min_y) <= 15) && !(intersects)) {
                if (((rndm_x + (plot_size_x / 2) + plot_border) <= player_x + (map_size / 2)) &&
                    ((rndm_x - (plot_size_x / 2)) - plot_border) >= player_x - (map_size / 2)) {

                    if (((rndm_z + (plot_size_z / 2) + plot_border) <= player_z + (map_size / 2)) &&
                        ((rndm_z - (plot_size_x / 2)) - plot_border) >= player_z - (map_size / 2)) {

                        mcpp::Coordinate origin(rndm_x - (plot_size_x / 2), max_y, rndm_z - (plot_size_z / 2));
                        mcpp::Coordinate bound (rndm_x + (plot_size_x / 2), max_y, rndm_z + (plot_size_z / 2));
                        entrance = {rndm_x, max_y, origin.z};

                        Plot plot(origin, bound, entrance);
                        plot.Plot_x = rndm_x;
                        plot.Plot_z = rndm_z;
                        plot.Plot_Size = plot_size_x * plot_size_z;

                        plots.push_back(plot);
                        plot_successful++;

                        plot_size_x++;
                        plot_size_z++;

                        if (plot_size_x > max_plot_size) {
                            plot_size_x = initial_size;
                            plot_size_z = initial_size;
                        }
                    }
                }
            }

            plot_attempts++;

            if (max_y > map_max_y) map_max_y = max_y;
            if (min_y < map_min_y) map_min_y = min_y;

            if ((plot_attempts >= plots_max) || (plot_successful > plots_min)) {
                max_plots = true;
            }
        }
    }

    return plots;
}
