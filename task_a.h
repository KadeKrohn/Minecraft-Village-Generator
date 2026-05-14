#ifndef TASK_A
#define TASK_A

#include <vector>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include "plots.h"
#include <cmath>

std::vector<Plot> find_plots(int x, int z, int size, int border, int seed, bool mode);

void terraform(std::vector<Plot>& plots);

void place_wall();

bool is_wood(const mcpp::BlockType& block);

bool is_leaves(const mcpp::BlockType& block);

std::vector<mcpp::Coordinate2D> add_waypoints(std::vector<Plot> plots);

bool is_bound(Plot plot, std::vector<std::vector<Plot>> plot_groups);

#endif