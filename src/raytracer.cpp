#include "src/raytracer.hpp"

#include "src/material.hpp"
#include "src/utils.hpp"

Color ray_color(const Ray& r, const Hittable& world, int depth) {
  // If we've exceeded the ray bounce limit, no more light is gathered
  if (depth <= 0) return Color(0, 0, 0);

  HitRecord rec;
  if (world.hit(r, 0.001, kInfinity, rec)) {
    Ray scattered;
    Color attenuation;
    if (rec.mat->scatter(r, rec, attenuation, scattered))
      return attenuation * ray_color(scattered, world, depth - 1);
    return Color(0, 0, 0);
  }

  // Background gradient (sky)
  Vec3 unit_direction = unit_vector(r.direction());
  auto t = 0.5 * (unit_direction.y() + 1.0);
  return (1.0 - t) * Color(1.0, 1.0, 1.0) + t * Color(0.5, 0.7, 1.0);
}
