#include <iostream>
#include <memory>

#include <cstdlib> // For system() function

#include <objects/camera.hpp>
#include <objects/color.hpp>
#include <objects/hittable.hpp>

#include <shapes/sphere.hpp>
#include <shapes/plane.hpp>

#include <materials/lambertian.hpp>
#include <materials/metal.hpp>
#include <materials/thin_film.hpp>

signed main() {
  hittable_list world;

  auto material_ground = std::make_shared<lambertian>(color(0.0, 0.0, 0.8));
  auto material_center = std::make_shared<lambertian>(color(0.9, 0.1, 0.1));
  auto material_right = std::make_shared<metal>(color(1.0, 1.0, 1.0), 0.4);
  auto material_left = std::make_shared<thin_film>(400, 1.33, 1.0);

  world.add(std::make_shared<sphere>(point3(0, 0.25, -1.5), 0.5, material_center));
  world.add(std::make_shared<sphere>(point3(1, -0.25, -1.5), 0.5, material_right));
  world.add(std::make_shared<sphere>(point3(-1, -0.25, -1.5), 0.5, material_left));
  // world.add(std::make_shared<sphere>(point3(0, -100.5, -1), 100, material_ground));
  world.add(std::make_shared<plane>(vec3(0, 1, 0), point3(0,-1,0), material_ground));

  camera cam("./images/out.ppm");

  // adjust camera parameters here
  cam.aspect_ratio = 16.0 / 9.0;
  cam.image_width = 1920;
  cam.max_depth = 5;
  cam.samples_per_pixel = 100;

  cam.render(world);

  std::cout << "\nImage rendered to ./images/out.ppm" << std::endl;

  // Convert PPM to PNG using ImageMagick
  std::cout << "Converting to PNG..." << std::endl;
  int result = system("magick ./images/out.ppm ./images/out.png");
  
  if (result == 0) {
    std::cout << "Successfully converted to ./images/out.png" << std::endl;
  } else {
    std::cout << "Conversion failed." << std::endl;
  }
  
  return 0;
}