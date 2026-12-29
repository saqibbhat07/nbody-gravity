#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "nbody/simulation.hpp"
#include "nbody/svg.hpp"
#include "nbody/systems.hpp"

int main(int argc, char** argv) {
    const std::string name = argc == 3 ? argv[1] : "";
    std::vector<nbody::Body> bodies;
    double duration = 0.0;
    if (name == "figure-eight") {
        bodies = nbody::figure_eight();
        // Stop part way round so the three bodies are easy to see.
        duration = 1.1 * nbody::figure_eight_period;
    } else if (name == "planets") {
        bodies = nbody::planets();
        duration = 16.0;
    } else {
        std::cerr << "usage: orbits figure-eight|planets output.svg\n";
        return 1;
    }

    try {
        constexpr double dt = 0.001;
        constexpr int steps_per_point = 10;
        const int steps = static_cast<int>(std::lround(duration / dt));

        nbody::Simulation simulation(bodies);
        const double start_energy = nbody::total_energy(simulation.bodies());
        std::vector<std::vector<nbody::Vec2>> paths(bodies.size());
        for (int step = 0; step <= steps; ++step) {
            if (step % steps_per_point == 0) {
                for (std::size_t i = 0; i < paths.size(); ++i) {
                    paths[i].push_back(simulation.bodies()[i].position);
                }
            }
            simulation.step(dt);
        }
        const double end_energy = nbody::total_energy(simulation.bodies());

        nbody::write_svg(argv[2], paths);
        std::cout << "Wrote " << argv[2] << "\nEnergy changed by "
                  << 100.0 * std::abs((end_energy - start_energy) / start_energy) << "%\n";
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
}
