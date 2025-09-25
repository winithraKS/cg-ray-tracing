#include <materials/thin_film.hpp>
#include <cmath>
#include <randomizer.hpp>

inline vec3 refract(const vec3& uv, const vec3& n, double etai_over_etat) {
	double cos_theta = fmin(dot(-uv, n), 1.0);
	vec3 r_out_perp = etai_over_etat * (uv + cos_theta * n);
	vec3 r_out_parallel = -sqrt(fabs(1.0 - r_out_perp.length_squared())) * n;
	return r_out_perp + r_out_parallel;
}

bool thin_film::scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const {
	vec3 unit_direction = unit_vector(r_in.direction());
	
	// Calculate reflection and refraction directions
	vec3 reflected = reflect(unit_direction, rec.normal);
	
	// For thin film, we need to consider both front and back surface reflections
	double cos_theta = fabs(dot(-unit_direction, rec.normal));
	
	if (random_double() < 0.3) {  
			// Reflection (with interference)
			attenuation = interference_color(cos_theta);
			scattered = ray(rec.p, reflected);
	} else {
			// Transmission (refraction through the film)
			double refraction_ratio = rec.front_face ? (1.0 / base_refraction) : base_refraction;
			vec3 refracted = refract(unit_direction, rec.normal, refraction_ratio);
			attenuation = color(1.0, 1.0, 1.0); // clear transmission
			scattered = ray(rec.p, refracted);
	}
	
	return true;
}

color thin_film::interference_color(double cos_theta) const {
	// Calculate interference for RGB wavelengths (in nanometers)
	double lambda_r = 650.0; // Red wavelength
	double lambda_g = 550.0; // Green wavelength  
	double lambda_b = 450.0; // Blue wavelength
	
	// Calculate phase difference for each wavelength
	double phase_r = (4.0 * M_PI * refraction_index * thickness * cos_theta) / lambda_r;
	double phase_g = (4.0 * M_PI * refraction_index * thickness * cos_theta) / lambda_g;
	double phase_b = (4.0 * M_PI * refraction_index * thickness * cos_theta) / lambda_b;
	
	// Interference intensity (cos² of phase difference)
	double intensity_r = (1.0 + cos(phase_r)) * 0.5;
	double intensity_g = (1.0 + cos(phase_g)) * 0.5;
	double intensity_b = (1.0 + cos(phase_b)) * 0.5;
	
	// Apply some saturation and brightness adjustments
	intensity_r = sqrt(intensity_r);  // Gamma correction for perception
	intensity_g = sqrt(intensity_g);
	intensity_b = sqrt(intensity_b);
	
	return color(intensity_r, intensity_g, intensity_b);
}