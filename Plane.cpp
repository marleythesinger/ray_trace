#include "Plane.hpp"
#include <cmath>

Plane::Plane(const Vector3& point, const Vector3& normal, const Color& color, double reflectivity)
    : Shape(color, reflectivity), point(point), normal(normal.normalize()) {}

double Plane::intersect(const Ray& ray) const {
  double denominator = ray.direction.dot(normal);
  if (std::fabs(denominator) < 1e-6) {  // checks if ray and plane are parallel
    return -1.0;
  }
  double t = (point - ray.origin).dot(normal) / denominator;
  return t > 0.0 ? t : -1.0;
}

Vector3 Plane::normalAt(const Vector3& /*point*/) const {
  return normal;
}
