#pragma once

#include "nbody/vec2.hpp"

namespace nbody {

struct Body {
    double mass = 1.0;
    Vec2 position;
    Vec2 velocity;
};

}  // namespace nbody
