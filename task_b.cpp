#include "task_b.h"

House create_building(Plot plot) {
    //Create and return the object
    mcpp::Coordinate origin = plot.origin;
    mcpp::Coordinate bound = plot.bound;
    House currHouse(origin, bound);
    currHouse.NewRoom();
    currHouse.setDoorLocations();
    return currHouse;
}

void build_buildings(std::vector<Plot> plots){ 
    std::vector<House> village; 
    std::cout << "\t Create house bounds" << std::endl;
    //Makes a new house object and adds it to the list.
    for (size_t i = 0; i < plots.size(); ++i){
        std::cout << "\t New Building" << std::endl;
        House currHouse = create_building(plots.at(i));
        village.push_back(currHouse);

    }

    std::cout << "\t Find Entrances" << std::endl;
    int avgX = 0;
    int avgZ = 0;

    //Get the middle of all the plot locations
    for (size_t i = 0; i < village.size(); ++i){
        avgX += (village.at(i).oX() + village.at(i).bX()) / 2;
        avgZ += (village.at(i).oZ() + village.at(i).bZ()) / 2;
    }

    avgX /= village.size();
    avgZ /= village.size();

    //Find front door for every house
    for (size_t i = 0; i < village.size(); ++i){
        plots.at(i).entrance = village.at(i).FindFrontDoor(avgX, avgZ);
    }

    std::cout << "\t Placing Furniture" << std::endl;
    //Place the furniture in every house
    for (size_t i = 0; i < village.size(); ++i){
        village.at(i).SetRoomTypes();
        village.at(i).CreateInterior();
    }
    //Generate the house - this isn't done earlier, just so everything can be generated at once.
    std::cout << "\t Generate Houses" << std::endl;
    for (size_t i = 0; i < village.size(); ++i){
        village.at(i).GenerateHouse();
        village.at(i).PlaceDoors();
        village.at(i).GenerateInterior();
    }

}