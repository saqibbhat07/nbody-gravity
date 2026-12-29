// Each test is run by name, so CTest can report them separately.

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "nbody/gravity.hpp"
#include "nbody/simulation.hpp"
#include "nbody/systems.hpp"

using namespace nbody;

namespace {

void check_close(const std::string& what, double actual, double expected, double tolerance) {
    if (!(std::abs(actual - expected) <= tolerance)) {
        throw std::runtime_error(what + ": got " + std::to_string(actual) + ", expected " +
                                 std::to_string(expected));
    }
}

void check_close(const std::string& what, Vec2 actual, Vec2 expected, double tolerance) {
    check_close(what + " x", actual.x, expected.x, tolerance);
    check_close(what + " y", actual.y, expected.y, tolerance);
}

std::vector<Vec2> pulls(const std::vector<Body>& bodies) {
    const auto result = accelerations(bodies);
    if (result.size() != bodies.size()) {
        throw std::runtime_error("expected one acceleration per body");
    }
    return result;
}

// Two unit masses, one apart, circling their midpoint with period pi * sqrt(2).
std::vector<Body> circular_pair() {
    const double speed = std::sqrt(0.5);
    return {{1.0, {0.5, 0.0}, {0.0, speed}}, {1.0, {-0.5, 0.0}, {0.0, -speed}}};
}

void vec2() {
    check_close("sum", Vec2{1, 2} + Vec2{3, 5}, {4, 7}, 0);
    check_close("difference", Vec2{1, 2} - Vec2{3, 5}, {-2, -3}, 0);
    check_close("scaled", 2.0 * Vec2{1, 2}, {2, 4}, 0);
    check_close("length", length({3, 4}), 5, 1e-15);
}

void lone_body() {
    check_close("lone body", pulls({{5.0, {1, 2}, {}}})[0], {0, 0}, 0);
}

void pull_strength() {
    const auto a = pulls({{3.0, {0, 0}, {}}, {5.0, {2, 0}, {}}});
    check_close("body 0", a[0], {5.0 / 4.0, 0}, 1e-12);
    check_close("body 1", a[1], {-3.0 / 4.0, 0}, 1e-12);
}

void pull_direction() {
    // Distance 5 and mass 25, so the pull has size 1 along (3, 4) / 5.
    const auto a = pulls({{1.0, {0, 0}, {}}, {25.0, {3, 4}, {}}});
    check_close("body 0", a[0], {0.6, 0.8}, 1e-12);
}

void equal_and_opposite() {
    const std::vector<Body> bodies{
        {1.0, {0, 0}, {}}, {2.0, {1, 0.5}, {}}, {4.0, {-0.3, 2}, {}}};
    const auto a = pulls(bodies);
    Vec2 total;
    for (std::size_t i = 0; i < bodies.size(); ++i) {
        total += bodies[i].mass * a[i];
    }
    check_close("total force", total, {0, 0}, 1e-12);
    if (length(a[0]) < 0.1) {
        throw std::runtime_error("bodies are not pulling on each other");
    }
}

// Runs for one period and checks that every body is back where it started.
void check_returns(const std::vector<Body>& start, double period, double tolerance) {
    constexpr int steps = 10000;
    Simulation simulation(start);
    for (int i = 0; i < steps; ++i) {
        simulation.step(period / steps);
    }
    for (std::size_t i = 0; i < start.size(); ++i) {
        check_close("body " + std::to_string(i), simulation.bodies()[i].position,
                    start[i].position, tolerance);
    }
}

void circular_orbit() { check_returns(circular_pair(), std::acos(-1.0) * std::sqrt(2.0), 1e-5); }

void figure_eight_orbit() { check_returns(figure_eight(), figure_eight_period, 1e-4); }

double largest_energy_error(int steps_per_period) {
    Simulation simulation(figure_eight());
    const double start = total_energy(simulation.bodies());
    double largest = 0.0;
    for (int i = 0; i < 5 * steps_per_period; ++i) {
        simulation.step(figure_eight_period / steps_per_period);
        largest = std::max(largest, std::abs(total_energy(simulation.bodies()) - start));
    }
    return largest;
}

void energy_error() {
    const double coarse = largest_energy_error(1000);
    const double fine = largest_energy_error(2000);
    check_close("energy error", fine, 0, 1e-4);
    // Leapfrog is second order: half the step, a quarter of the error.
    check_close("error ratio", coarse / fine, 4, 0.2);
}

}  // namespace

int main(int argc, char** argv) {
    const std::map<std::string, std::function<void()>> tests{
        {"vec2", vec2},
        {"lone_body", lone_body},
        {"pull_strength", pull_strength},
        {"pull_direction", pull_direction},
        {"equal_and_opposite", equal_and_opposite},
        {"circular_orbit", circular_orbit},
        {"figure_eight", figure_eight_orbit},
        {"energy_error", energy_error},
    };
    const auto test = argc == 2 ? tests.find(argv[1]) : tests.end();
    if (test == tests.end()) {
        std::cerr << "usage: nbody_tests <test name>\n";
        return 2;
    }
    try {
        test->second();
    } catch (const std::exception& error) {
        std::cerr << "FAILED: " << error.what() << '\n';
        return 1;
    }
    std::cout << "passed\n";
}
