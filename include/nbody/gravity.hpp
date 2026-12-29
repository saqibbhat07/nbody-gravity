#pragma once

#include <vector>

#include "nbody/body.hpp"

namespace nbody {

// Returns the acceleration of every body, in the same order as `bodies`.
// Units are chosen so that the gravitational constant G is 1.
std::vector<Vec2> accelerations(const std::vector<Body>& bodies);

}  // namespace nbody
