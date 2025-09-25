#include <cmath>

#include <objects/interval.hpp>
#include <objects/color.hpp>
#include <objects/vec3.hpp>

// color utility function definitions
double linear_to_gamma(double linear) {
  if(linear > 0) {
    return std::sqrt(linear);
  }
  return 0;
}

color get_color_byte(color c) {
  // TODO: Convert the color from linear space to gamma space
  // Gamma correction
  double r = linear_to_gamma(c.x());
  double g = linear_to_gamma(c.y());
  double b = linear_to_gamma(c.z());

  // Clamp to [0,255] and cast to int
  int ir = static_cast<int>(std::clamp(255.999 * r, 0.0, 255.0));
  int ig = static_cast<int>(std::clamp(255.999 * g, 0.0, 255.0));
  int ib = static_cast<int>(std::clamp(255.999 * b, 0.0, 255.0));

  // Store as doubles in color object, but representing integers
  return color(ir, ig, ib);
}