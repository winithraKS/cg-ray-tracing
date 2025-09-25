#ifndef __PLANE_HPP__
#define __PLANE_HPP__

#include <algorithm>
#include <memory>

#include <objects/color.hpp>
#include <objects/hittable.hpp>

#include <materials/base.hpp>

class plane: public hittable {
public:
  vec3 normal;
  point3 point;
  std::shared_ptr<material> mat;

  plane(vec3 _normal, point3 _point, std::shared_ptr<material> _material) : normal(_normal), point(_point), mat(_material) {}

  bool hit(const ray& r, interval ray_interval, hit_record& rec) const override;
};

#endif