
#include <mcpp/mcpp.h>
#include <vector>
#include <iostream>
#include <ctime>

#include "plots.h"
#include "utils.h"
#include "task_a.h"
#include "task_b.h"
#include "task_c.h"

int main(const int argc, const char *const *const argv) {
    print_student_details() ;

    mcpp::MinecraftConnection mc;

    // Read command line arguments:

    int loc_x =  180;
    int loc_z =  -341;
    int village_size = 100 ;
    int plot_border = 10 ;
    int seed = 0 ;
    bool testmode = false ;

    if (village_size > 0 && plot_border >= 0) {

    // Demonstrating how to read command line arguments: REMOVE IN FINAL PROGRAM
    std::cout << "There are " << argc << " command line arguments." << std::endl ;
    if (argc >= 7) {
        loc_x = std::stoi(argv[1]);
        loc_z = std::stoi(argv[2]);
        village_size = std::stoi(argv[3]);
        plot_border = std::stoi(argv[4]);
        seed = std::stoi(argv[5]);
        if (std::string(argv[6]) == "1") {
        testmode = "true";
        } else {
            testmode = false;
        }
    }

    print_command_line_arguments(loc_x, loc_z, village_size, plot_border, seed, testmode) ;

    // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    // Task A
    std::cout << "Task A: Finding Plots and Terraforming" << std::endl ;

    std::cout << "\t Finding plots..." << std::endl ;

    // Insert finding plots here.
    std::vector<Plot> plots = find_plots(loc_x, loc_z, village_size, plot_border, seed, testmode) ;

    std::cout << "\t Doing some landscaping..." << std::endl ;

    // Insert terraforming here.
    terraform(plots);

    // Insert Placing a wall here.
    std::cout << "\t Placing a cool wall around the village..." << std::endl ;
    place_wall() ;

    std::vector<mcpp::Coordinate2D> waypoints = add_waypoints(plots);
    if (waypoints.size() < 1) {
        std::cout << "Error no valid waypoints found" << std::endl;
    } else {
        std::cout << "successfully generated waypoints" << std::endl;
    }
    
    // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    // Task B
    std::cout << "Task B: Building Houses" << std::endl ;
    build_buildings(plots) ;

    // ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    // Task C
 std::cout << "Task C: Pathfinding" << std::endl ;

 std::cout << "Setting Waypoints as Coordinates..." << std::endl ;
 std::vector<mcpp::Coordinate> waypointsAsCoords ;
 for (mcpp::Coordinate2D wp : waypoints) {
  int wpY = mc.getHeight(wp) ;
  mcpp::Coordinate wpCoord = mcpp::Coordinate(wp.x, wpY, wp.z) ;
  waypointsAsCoords.push_back(wpCoord) ; 
  std::cout << "Added " << wpCoord << std::endl ;
 }

 std::cout << "Connecting waypoints with a fancy path..." << std::endl ;
 connect_waypoints(waypointsAsCoords) ;

 std::vector<mcpp::Coordinate> housePos ;
 std::cout << "Getting Entraces to Houses..." << std::endl ;
 for (Plot p : plots) {
    std::cout << "Adding " << p.entrance << std::endl ;
    housePos.push_back(p.entrance) ;
 }
 
 std::cout << "Connecting buildings to waypoints with more fancy paths..." << std::endl ;
 connect_buildings(waypointsAsCoords, housePos) ;

 std::cout << "Building waypoint structures..." << std::endl ;
  build_waypoint_structures(waypointsAsCoords) ;
    } else {
        if (village_size <= 0) {
            std::cout << "Invalid village size" << std::endl;
        }
        if (plot_border < 0) {
            std::cout << "Invalid plot_border size" << std::endl;
        }
    }

    return 0;
} 
