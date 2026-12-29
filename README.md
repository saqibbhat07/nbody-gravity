# N-Body Gravity

A C++17 simulation of bodies pulling on each other with gravity. It uses only the
standard library and draws its own pictures.

![Three bodies on a figure-eight orbit](images/figure-eight.svg)

Three equal masses can chase each other around a single figure-eight path. This
orbit is a good test, because a mistake in the physics stops it from repeating.

![Three planets orbiting a star](images/planets.svg)

## Build and run

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build
./build/orbits figure-eight figure-eight.svg
./build/orbits planets planets.svg
```

## How it works

Every body is pulled by every other body, with strength mass / distance². The
program adds up those pulls, then moves everything forward a small step with the
leapfrog method. Its energy error stays small instead of steadily growing.

## What the tests check

- The pull between two bodies has the right size and direction.
- Forces between bodies are equal and opposite.
- A circular orbit and the figure-eight both return to where they started.
- Halving the time step cuts the energy error to a quarter.

## Limits

- Motion is in two dimensions.
- Work grows with the square of the number of bodies, so it suits small systems.
- The time step is fixed, so very close encounters are inaccurate.
