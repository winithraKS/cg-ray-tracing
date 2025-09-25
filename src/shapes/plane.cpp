#include <cmath>

#include <shapes/plane.hpp>

#include <objects/color.hpp>
#include <objects/interval.hpp>
#include <objects/hit_record.hpp>
#include <objects/vec3.hpp>

bool plane::hit(const ray& r, interval ray_interval, hit_record& rec) const {
  // TODO: Write the sphere-ray intersection function
  double denominator = dot(normal, r.direction());
    
  if (std::fabs(denominator) < 1e-8) {
      return false;
  }
  
  // Calculate constant from point: normal·point = constant
  double plane_constant = dot(normal, point);
  double t = (plane_constant - dot(normal, r.origin())) / denominator;
  
  if (t < ray_interval.min || t > ray_interval.max) {
      return false;
  }
  
  rec.t = t;
  rec.p = r.at(t);
  rec.normal = normal;
  rec.front_face = dot(r.direction(), normal) < 0;
  
  if (!rec.front_face) {
      rec.normal = -normal;
  }
  
  rec.mat = mat;
  return true;
}