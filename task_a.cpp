#include "task_a.h"

mcpp::MinecraftConnection mc;

#define lowest_y -64
#define highest_y 319
#define initial_size 14
#define max_plot_size 20
#define plots_max 1000
static int player_x;
static int player_y;
static int player_z;
static int border_size;
static int Seed;
static bool test_mode;
static int map_size;
static int map_max_y = lowest_y;
static int map_min_y = highest_y;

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

    for (int rndm_z = (Z - (size / 2)); rndm_z <= (Z + (size / 2)) - 5 &&
    !max_plots; rndm_z += 5) { // loops through xz values until enough plots are made
    for (int rndm_x = (X - (size / 2)); rndm_x <= (X + (size / 2)) - 5; rndm_x += 5) {
        water = 0.0;
        max_y = lowest_y;
        min_y = highest_y;
        bool heightFound;
        //std::cout << rndm_x << " " << rndm_z;
        for (int px = rndm_x; px < rndm_x + plot_size_x; px++) {
            for (int pz = rndm_z; pz < rndm_z + plot_size_z; pz++) {
                heightFound = false;
                for (int py = loc2.y; py >= loc1.y; py--) {
                    int lx = px - loc1.x;
                    int ly = py - loc1.y;
                    int lz = pz - loc1.z;
                    if (lx >= 0 && ly >= 0 && lz >= 0 && lx <= chunkX &&
                    ly <= chunkY && lz <= chunkZ) {
                        mcpp::BlockType block = chunk.get(lx, ly, lz);
                        if (block != mcpp::Blocks::AIR && !(heightFound)) {
                            if (block == mcpp::Blocks::STILL_WATER || block == mcpp::Blocks::FLOWING_WATER){
                                water += 1.0;
                            } else if (is_wood(block) || is_leaves(block)) {
                                mc.setBlock({px, py, pz}, mcpp::Blocks::AIR);
                            }
                            if (py > max_y) {
                                max_y = py;
                            } if (py < min_y) {
                                min_y = py;
                            } 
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
            (rndm_z + (plot_size_z / 2) + plot_border >= plots[i].origin.z)) {
                intersects = true;
            } // checks that plot doesn't intersect with any other plots/plot borders
        }

        double area = (plot_size_x + plot_border) * (plot_size_z + plot_border);
        water /= area;
//enures that plot is valid (no more than 15% water by area, has a height 
//discrepancy no more than 15 and doesn't intersect with other plots or the village edges)
        if ((water <= 0.15) && ((max_y - min_y) <= 15) && !(intersects)) {
            if (((rndm_x + (plot_size_x / 2) + plot_border) <= player_x + (map_size / 2)) &&
            ((rndm_x - (plot_size_x / 2)) - plot_border) >= player_x - (map_size / 2)) {
               if (((rndm_z + (plot_size_z / 2) + plot_border) <= player_z + (map_size / 2)) &&
               ((rndm_z - (plot_size_x / 2)) - plot_border) >= player_z - (map_size / 2)) {
                    mcpp::Coordinate origin(rndm_x - (plot_size_x / 2), max_y, rndm_z - (plot_size_z / 2));
                    mcpp::Coordinate bound(rndm_x + (plot_size_x / 2), max_y, rndm_z + (plot_size_z / 2));
                    entrance.x = rndm_x;
                    entrance.y = max_y;
                    entrance.z = origin.z;
                    Plot plot(origin, bound, entrance);
                    plot.Plot_x = rndm_x;
                    plot.Plot_z = rndm_z;
                    plot.Plot_Size = plot_size_x * plot_size_z;
                    std::cout << "min y: " << min_y << " max y: " << max_y << std::endl;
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
        if (max_y > map_max_y) {
            map_max_y = max_y;
        } if (min_y < map_min_y) {
            map_min_y = min_y;
        }
        if ((plot_attempts >= plots_max) || (plot_successful > plots_min)) {
            max_plots = true;
        } //checks if enough plots have been made
    }
    }
    return plots; 
}

void terraform(std::vector<Plot>& plots) {
    for (size_t i = 0; i < plots.size(); i++) {
    int max_y = lowest_y;
    int min_y = highest_y;
    int x, y, z;
    mcpp::Coordinate block_coord(0, 0, 0);
    mcpp::Coordinate loc1(plots[i].origin.x, map_min_y, plots[i].origin.z);
    mcpp::Coordinate loc2(plots[i].bound.x, map_max_y, plots[i].bound.z);
    mcpp::Chunk chunk = mc.getBlocks(loc1, loc2);
    bool found;
    for (x = plots[i].origin.x; x <= plots[i].bound.x; x++) {
        for (z = plots[i].origin.z; z <= plots[i].bound.z; z++) {
            found = false;
            for (y = map_max_y; (y >= map_min_y) && !found; y--) {
                mcpp::BlockType block = chunk.get((x - loc1.x), (y - map_min_y), (z - loc1.z));
                if (!(block == mcpp::Blocks::AIR)) {
                    if (y > max_y) {
                        max_y = y;
                    } if (y < min_y) {
                        min_y = y;
                    }
                    found = true;
                }
            }
        }
    } // gets the maximum height of the plot
    std::cout << "min y: " << min_y << " max y: " << max_y << std::endl;
    plots[i].bound.y = max_y;
    plots[i].origin.y = max_y;
    plots[i].entrance.y = max_y;
    mcpp::Coordinate origin(plots[i].origin.x, min_y, plots[i].origin.z);
    mc.setBlocks(origin, plots[i].bound, mcpp::Blocks::POLISHED_GRANITE);
// creates a flat platform at the top of the plot form the origin to the bound
    for (int y = max_y; y >= min_y; y--) {
        for (x = plots[i].origin.x + (y - max_y); x <= plots[i].bound.x + (max_y - y); x++) {
            for (z = plots[i].origin.z + (y - max_y); z <= plots[i].bound.z + (max_y - y); z++) {
                if ((x < plots[i].origin.x) || (z < plots[i].origin.z) || 
                (x >= plots[i].bound.x) || (z >= plots[i].bound.z)) {
                    block_coord.x = x;
                    block_coord.y = y;
                    block_coord.z = z;
                    if (y == max_y) {
                        if (mc.getBlock(block_coord) == mcpp::Blocks::POLISHED_GRANITE) {
                            block_coord.y = y - 1;
                        }
                    } 
                    mc.setBlock(block_coord, mcpp::Blocks::GRASS);
                }
            }
        }
    } //flattens out terrain
}
}

void place_wall() { //places wall around the village
    int size = map_size;
    mcpp::Coordinate2D SW((player_x - (size / 2)), (player_z - (size / 2)));
    mcpp::Coordinate2D NW((player_x - (size / 2)), (player_z + (size / 2)));
    mcpp::Coordinate2D SE((player_x + (size / 2)), (player_z - (size / 2)));
    mcpp::Coordinate2D NE((player_x + (size / 2)), (player_z + (size / 2)));
    auto block = mcpp::Blocks::COBBLESTONE;
    if (map_max_y + 4 >= highest_y) {
        map_max_y = highest_y - 4;
    }
    mc.setBlocks({SW.x, map_min_y, SW.z}, {NW.x, map_max_y + 4, NW.z}, block);
    mc.setBlocks({NW.x, map_min_y, NW.z}, {NE.x, map_max_y + 4, NE.z}, block);
    mc.setBlocks({NE.x, map_min_y, NE.z}, {SE.x, map_max_y + 4, SE.z}, block);
    mc.setBlocks({SE.x, map_min_y, SE.z}, {SW.x, map_max_y + 4, SW.z}, block);
}

std::vector<mcpp::Coordinate2D> add_waypoints(std::vector<Plot> plots) {
    int x, z, min_distance;
    size_t id = 0;
    size_t id2 = 0;
    std::vector<Plot> plot_group;
    std::vector<std::vector<Plot>> plot_groups;
    std::vector<mcpp::Coordinate2D> waypoints;
    mcpp::Coordinate2D location;
    if (plots.size() > 3) {
        for (size_t i = 0; i < plots.size(); i++) {
            if (!(is_bound(plots[i], plot_groups))) {
            min_distance = (map_size * map_size) * 3;
            plot_group.push_back(plots[i]);
            for (size_t l = 0; l < plots.size(); l++) {
                if (l != i && !(is_bound(plots[l], plot_groups))) {
                    x = abs(plots[i].Plot_x - plots[l].Plot_x);
                    z = abs(plots[i].Plot_z - plots[l].Plot_z);
                    if ((x * x) + (z * z) < min_distance) {
                    min_distance = (x * x) + (z * z);
                    }
                } 
            } // finds the closest plot to the chosen plot
            for (size_t l = 0; l < plots.size(); l++) {
                if (l != i) {
                    x = abs(plots[i].Plot_x - plots[l].Plot_x);
                    z = abs(plots[i].Plot_z - plots[l].Plot_z);
                    if ((x * x) + (z * z) == min_distance) {
                    id = l;
                    }
                } 
            } // sets id to the index of the closest plot
            min_distance = (map_size * map_size) * 3;
            for (size_t l = 0; l < plots.size(); l++) {
                if (l != i && l != id && !(is_bound(plots[l], plot_groups))) {
                    x = abs(plots[i].Plot_x - plots[l].Plot_x);
                    z = abs(plots[i].Plot_z - plots[l].Plot_z);
                    if ((x * x) + (z * z) < min_distance) {
                    min_distance = (x * x) + (z * z);
                    }
                } 
            } // finds the next closest plot
            for (size_t l = 0; l < plots.size(); l++) {
                if (l != i && l != id) {
                    x = abs(plots[i].Plot_x - plots[l].Plot_x);
                    z = abs(plots[i].Plot_z - plots[l].Plot_z);
                    if ((x * x) + (z * z) == min_distance) {
                    id2 = l;
                    }
                } 
            } // sets id2 to the index of the next closest plot
            plot_group.push_back(plots[id]);
            plot_group.push_back(plots[id2]);
            plot_groups.push_back(plot_group);
            plot_group.clear();
        }
        }
    } else {
        for (size_t i = 0; i < plots.size(); i++) {
            plot_group.push_back(plots[i]);
        }
        plot_groups.push_back(plot_group);
    } // skips previous logic if there are 3 or less groups and adds them directly
    int group_size;
        for (size_t i = 0; i < plot_groups.size(); i++) {
            x = 0;
            z = 0;
            group_size = 0;
            for (size_t l = 0; l < plot_groups[i].size(); l++) {
                x += plot_groups[i][l].Plot_x;
                z += plot_groups[i][l].Plot_z;
                std::cout << "( " << plot_groups[i][l].Plot_x
                << ", " << plot_groups[i][l].Plot_z << ")" << std::endl;
                std::cout << x << std::endl;
                group_size++;
            }
            x /= group_size;
            z /= group_size;
            std::cout << x << std::endl;
            for (size_t j = 0; j < plots.size(); j++) {
                if (x <= plots[j].bound.x && x >= plots[j].origin.x
                && z <= plots[j].bound.z && z >= plots[j].origin.z) {
                    if (abs(x - plots[j].bound.x) < abs(x - plots[j].origin.x)) {
                        x = plots[j].bound.x + 1;
                    } else {
                        x = plots[j].origin.x - 1;
                    }
                }
            }
            location.x = x;
            location.z = z;
            waypoints.push_back(location);
    } // averages out plot coordinates and saves the result as a waypoint
    return waypoints;
}

bool is_bound(Plot plot, std::vector<std::vector<Plot>> plot_groups) {
    bool defined = false;
    for (size_t l = 0; l < plot_groups.size(); l++) {
        for (size_t k = 0; k < plot_groups[l].size(); k++) {
            if (plot_groups[l][k].origin == plot.origin) {
                        defined = true;
            }
        }
    }
    return defined;
} //checks if plot has already been used in a waypoint

bool is_wood(const mcpp::BlockType& block) {
    return block == mcpp::Blocks::OAK_WOOD
        || block == mcpp::Blocks::SPRUCE_WOOD
        || block == mcpp::Blocks::BIRCH_WOOD
        || block == mcpp::Blocks::JUNGLE_WOOD
        || block == mcpp::Blocks::ACACIA_WOOD
        || block == mcpp::Blocks::DARK_OAK_WOOD;
} // checks if a block is wood

bool is_leaves(const mcpp::BlockType& block) {
    return block == mcpp::Blocks::OAK_LEAVES
        || block == mcpp::Blocks::BIRCH_LEAVES
        || block == mcpp::Blocks::SPRUCE_LEAVES
        || block == mcpp::Blocks::JUNGLE_LEAVES
        || block == mcpp::Blocks::ACACIA_LEAVES
        || block == mcpp::Blocks::DARK_OAK_LEAVES;
} // checks if a block is a leaf block