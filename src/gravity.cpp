#include "nbody/gravity.hpp"

#include <cstddef>

namespace nbody {

// Body j pulls body i towards itself with acceleration mass_j / distance^2.
// Multiplying by offset / distance gives that pull its direction, which is
// where the distance cubed comes from.
std::vector<Vec2> accelerations(const std::vector<Body>& bodies) {
    std::vector<Vec2> result(bodies.size());
    for (std::size_t i = 0; i < bodies.size(); ++i) {
        for (std::size_t j = 0; j < bodies.size(); ++j) {
            if (j == i) {
                continue;
            }
            const Vec2 offset = bodies[j].position - bodies[i].position;
            const double distance = length(offset);
            result[i] += bodies[j].mass / (distance * distance * distance) * offset;
        }
    }
    return result;
}

}  // namespace nbody
