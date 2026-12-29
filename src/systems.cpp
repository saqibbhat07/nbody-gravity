#include "nbody/systems.hpp"

#include <cmath>

namespace nbody {

// Starting values published by Chenciner and Montgomery (2000).
std::vector<Body> figure_eight() {
    const Vec2 p{0.97000436, -0.24308753};
    const Vec2 v{-0.93240737, -0.86473146};
    return {
        {1.0, p, -0.5 * v},
        {1.0, -1.0 * p, -0.5 * v},
        {1.0, {0.0, 0.0}, v},
    };
}

std::vector<Body> planets() {
    constexpr double star_mass = 1.0;
    std::vector<Body> bodies{{star_mass, {}, {}}};

    // speed_factor 1 gives a circle; other values give an ellipse.
    const auto add_planet = [&](double mass, double distance, double speed_factor) {
        const double speed = speed_factor * std::sqrt(star_mass / distance);
        bodies.push_back({mass, {distance, 0.0}, {0.0, speed}});
        // Give the star the opposite push so the system does not drift away.
        bodies[0].velocity += -(mass / star_mass) * Vec2{0.0, speed};
    };
    add_planet(1e-5, 0.5, 1.0);
    add_planet(3e-5, 1.0, 1.1);
    add_planet(1e-4, 2.0, 0.9);
    return bodies;
}

}  // namespace nbody
