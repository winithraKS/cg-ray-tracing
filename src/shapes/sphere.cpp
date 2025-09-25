#include <cmath>

#include <shapes/sphere.hpp>

#include <objects/color.hpp>
#include <objects/interval.hpp>
#include <objects/hit_record.hpp>
#include <objects/vec3.hpp>

bool sphere::hit(const ray& r, interval ray_interval, hit_record& rec) const {
  // TODO: Write the sphere-ray intersection function
  vec3 oc = r.origin() - center;
  double a = r.direction().length_squared();
  double half_b = dot(oc, r.direction());
  double c = oc.length_squared() - radius * radius;

  double discriminant = half_b * half_b - a * c;
  
  // No intersection if discriminant is negative
  if (discriminant < 0) return false;

  double sqrtd = std::sqrt(discriminant);

  // Find the nearest root that lies within the acceptable range
  double root = (-half_b - sqrtd) / a;
  if (root <= ray_interval.min || root >= ray_interval.max) {
    root = (-half_b + sqrtd) / a;
    if (root <= ray_interval.min || root >= ray_interval.max)
      return false;
  }

  rec.t = root;
  rec.p = r.at(rec.t);
  vec3 outward_normal = (rec.p - center) / radius;
  rec.set_face_normal(r, outward_normal);
  rec.mat = mat;

  return true;
}