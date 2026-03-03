#ifndef RAYTRACER_HPP
#define RAYTRACER_HPP

#include "src/color.hpp"
#include "src/hittable.hpp"
#include "src/ray.hpp"

// Ray color computation (recursive path tracing)
Color ray_color(const Ray& r, const Hittable& world, int depth);

#endif  // RAYTRACER_HPP
