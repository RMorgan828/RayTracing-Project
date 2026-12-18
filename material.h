#ifndef MATERIAL_H
#define MATERIAL_H
#include "color.h"
#include "hittable.h"

class material {
  public:
    virtual ~material() = default;

    virtual bool scatter(
        const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered
    ) const {
        return false;
    }
};
class lambertian : public material {
  public:
    lambertian(const color& albedo) : albedo(albedo) {}

    bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered)
    const override {
        auto scatter_direction = rec.normal + random_unit_vector();
        if (scatter_direction.near_zero())
            scatter_direction = rec.normal;
        scattered = ray(rec.p, scatter_direction);
        attenuation = albedo;
        return true;
    }

  private:
    color albedo;
};
class metal : public material {
  public:
    metal(const color& albedo, double fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz : 1) {}

    bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered)
    const override {
        vec3 reflected = reflect(r_in.direction(), rec.normal);
        reflected = unit_vector(reflected) + (fuzz * random_unit_vector());
        scattered = ray(rec.p, reflected);
        attenuation = albedo;
        return (dot(scattered.direction(), rec.normal) > 0);
    }

  private:
    color albedo;
    double fuzz;
};
class dielectric : public material {
  public:
    dielectric(const double index) : refraction_index(index) {}
    
    bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scatter) const override{
      attenuation = color(1.0,1.0,1.0);
      double ri = rec.front_face ? 1/refraction_index : refraction_index;
      vec3 ur_in = unit_vector(r_in.direction());
      vec3 direction;
      double cos_theta = std::fmin(dot(-ur_in, rec.normal), 1);
      double sin_theta = std::sqrt(1 - cos_theta * cos_theta);
      bool cannot_refract = sin_theta * ri > 1;

      if(cannot_refract || random_double() < reflectance(cos_theta, ri)){
        direction = reflect(ur_in, rec.normal);
          }
      else{
        direction = refract(ur_in, rec.normal, ri);
      }
      scatter = ray(rec.p, direction);
      return true;
      }


  private:
    double refraction_index;
    static double reflectance(double cosine, double ri) {
    double R_zero = std::pow((1-ri)/(1+ri), 2);
    double R_theta = R_zero +(1-R_zero) * std::pow(1 - cosine, 5);
    return R_theta;
}
};
#endif