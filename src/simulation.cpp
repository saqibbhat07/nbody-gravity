#include "nbody/simulation.hpp"

#include <cstddef>
#include <utility>

#include "nbody/gravity.hpp"

namespace nbody {

Simulation::Simulation(std::vector<Body> bodies)
    : bodies_(std::move(bodies)), accelerations_(accelerations(bodies_)) {}

// Leapfrog: half a velocity update, a full position update, then the other
// half of the velocity update using the pull at the new positions. Unlike the
// simplest method (Euler), its energy error does not keep growing.
void Simulation::step(double dt) {
    for (std::size_t i = 0; i < bodies_.size(); ++i) {
        bodies_[i].velocity += 0.5 * dt * accelerations_[i];
        bodies_[i].position += dt * bodies_[i].velocity;
    }
    accelerations_ = accelerations(bodies_);
    for (std::size_t i = 0; i < bodies_.size(); ++i) {
        bodies_[i].velocity += 0.5 * dt * accelerations_[i];
    }
}

double total_energy(const std::vector<Body>& bodies) {
    double energy = 0.0;
    for (std::size_t i = 0; i < bodies.size(); ++i) {
        const double speed = length(bodies[i].velocity);
        energy += 0.5 * bodies[i].mass * speed * speed;
        // Start at i + 1 so that each pair is counted once.
        for (std::size_t j = i + 1; j < bodies.size(); ++j) {
            const double distance = length(bodies[j].position - bodies[i].position);
            energy -= bodies[i].mass * bodies[j].mass / distance;
        }
    }
    return energy;
}

}  // namespace nbody
