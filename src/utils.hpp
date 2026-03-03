#ifndef UTILS_HPP
#define UTILS_HPP

#include <cmath>
#include <limits>
#include <random>

#include "src/vec3.hpp"

// Constants
const double kInfinity = std::numeric_limits<double>::infinity();
const double kPi = 3.1415926535897932385;

// Utility functions
inline double degrees_to_radians(double degrees) {
  return degrees * kPi / 180.0;
}

inline double clamp(double x, double min, double max) {
  if (x < min) return min;
  if (x > max) return max;
  return x;
}

// Random number generation
inline double random_double() {
  static std::uniform_real_distribution<double> distribution(0.0, 1.0);
  static std::mt19937 generator;
  return distribution(generator);
}

inline double random_double(double min, double max) {
  return min + (max - min) * random_double();
}

inline Vec3 random_vec3() {
  return Vec3(random_double(), random_double(), random_double());
}

inline Vec3 random_vec3(double min, double max) {
  return Vec3(random_double(min, max), random_double(min, max),
              random_double(min, max));
}

inline Vec3 random_in_unit_sphere() {
  while (true) {
    auto p = random_vec3(-1, 1);
    if (p.length_squared() < 1) return p;
  }
}

inline Vec3 random_unit_vector() {
  return unit_vector(random_in_unit_sphere());
}

inline Vec3 random_in_hemisphere(const Vec3& normal) {
  Vec3 in_unit_sphere = random_in_unit_sphere();
  if (dot(in_unit_sphere, normal) > 0.0)
    return in_unit_sphere;
  else
    return -in_unit_sphere;
}

inline Vec3 random_in_unit_disk() {
  while (true) {
    auto p = Vec3(random_double(-1, 1), random_double(-1, 1), 0);
    if (p.length_squared() < 1) return p;
  }
}

inline Vec3 reflect(const Vec3& v, const Vec3& n) { return v - 2 * dot(v, n) * n; }

inline Vec3 refract(const Vec3& uv, const Vec3& n, double etai_over_etat) {
  auto cos_theta = std::fmin(dot(-uv, n), 1.0);
  Vec3 r_out_perp = etai_over_etat * (uv + cos_theta * n);
  Vec3 r_out_parallel = -std::sqrt(std::fabs(1.0 - r_out_perp.length_squared())) * n;
  return r_out_perp + r_out_parallel;
}

#endif  // UTILS_HPP
