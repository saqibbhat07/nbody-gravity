#pragma once

#include <string>
#include <vector>

#include "nbody/vec2.hpp"

namespace nbody {

// Draws one coloured line per path, with a dot where each path ends.
// Throws std::runtime_error if the file cannot be written.
void write_svg(const std::string& filename, const std::vector<std::vector<Vec2>>& paths);

}  // namespace nbody
