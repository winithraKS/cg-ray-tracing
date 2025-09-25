#ifndef __THIN_FILM_HPP__
#define __THIN_FILM_HPP__

#include <materials/base.hpp>

class thin_film : public material {
public:
    double thickness;          // Film thickness in nanometers
    double refraction_index;   // Refraction index of the film
    double base_refraction;    // Refraction index of base material (usually 1.5 for glass)
    
    thin_film(double _thickness, double _refraction_index = 1.33, double _base_refraction = 1.5) 
        : thickness(_thickness), refraction_index(_refraction_index), base_refraction(_base_refraction) {}

    bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const override;

private:
    color interference_color(double cos_theta) const;
    double reflectance(double cos_theta, double wavelength) const;
};

#endif