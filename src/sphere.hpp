#ifndef SPHERE_HPP
#define SPHERE_HPP

#include <cmath>
#include <memory>

#include "src/hittable.hpp"
#include "src/vec3.hpp"

class Sphere : public Hittable {
 public:
  Sphere() {}
  Sphere(Point3 cen, double r, std::shared_ptr<Material> m)
      : center_(cen), radius_(r), mat_(m) {}

  bool hit(const Ray& r, double t_min, double t_max,
           HitRecord& rec) const override {
    Vec3 oc = r.origin() - center_;
    auto a = r.direction().length_squared();
    auto half_b = dot(oc, r.direction());
    auto c = oc.length_squared() - radius_ * radius_;

    auto discriminant = half_b * half_b - a * c;
    if (discriminant < 0) return false;
    auto sqrtd = std::sqrt(discriminant);

    // Find the nearest root that lies in the acceptable range
    auto root = (-half_b - sqrtd) / a;
    if (root < t_min || t_max < root) {
      root = (-half_b + sqrtd) / a;
      if (root < t_min || t_max < root) return false;
    }

    rec.t = root;
    rec.p = r.at(rec.t);
    Vec3 outward_normal = (rec.p - center_) / radius_;
    rec.set_face_normal(r, outward_normal);
    rec.mat = mat_;

    return true;
  }

 private:
  Point3 center_;
  double radius_;
  std::shared_ptr<Material> mat_;
};

#endif  // SPHERE_HPP
