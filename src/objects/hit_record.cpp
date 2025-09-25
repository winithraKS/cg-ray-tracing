#include <objects/hit_record.hpp>

// hit_record method definitions
void hit_record::set_face_normal(const ray& r, const vec3& outward_normal) {
  // TODO: Set the normal direction based on the ray direction and the outward normal
  // Determine if the ray is hitting the front face or back face
  front_face = dot(r.direction(), outward_normal) < 0;
  
  // Set the normal to always point against the ray direction
  normal = front_face ? outward_normal : -outward_normal;
  return ;
}