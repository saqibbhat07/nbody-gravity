#pragma once

#include <vector>

#include "nbody/body.hpp"

namespace nbody {

class Simulation {
public:
    explicit Simulation(std::vector<Body> bodies);

    // Moves every body forward by dt, using the leapfrog method.
    void step(double dt);

    const std::vector<Body>& bodies() const { return bodies_; }

private:
    std::vector<Body> bodies_;
    std::vector<Vec2> accelerations_;
};

// Kinetic plus potential energy. It should stay constant as bodies move.
double total_energy(const std::vector<Body>& bodies);

}  // namespace nbody
