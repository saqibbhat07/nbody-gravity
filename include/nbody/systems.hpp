#pragma once

#include <vector>

#include "nbody/body.hpp"

namespace nbody {

// Time for the figure-eight orbit to repeat.
constexpr double figure_eight_period = 6.32591398;

// Three equal masses chasing each other around one figure-eight path.
std::vector<Body> figure_eight();

// A heavy star with three light planets.
std::vector<Body> planets();

}  // namespace nbody
