#include "plots.h"

Plot::Plot(mcpp::Coordinate origin, mcpp::Coordinate bound, mcpp::Coordinate entrance) {
    this->origin = origin;
    this->bound = bound;
    this->entrance = entrance;
}
