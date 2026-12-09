// c++ file for sphere subclass
#include "Sphere.hpp"
#include <cmath>

Sphere::Sphere(const Vector3& center, double radius, const Color& color, double reflectivity)
    : Shape(color, reflectivity), center(center), radius(radius) {}

double Sphere::intersect(const Ray& ray) const {
  const Vector3& s = ray.origin;
  const Vector3& d = ray.direction;
  const Vector3& c = center;
  double r = radius;
  Vector3 sc = s - c;
  double A = d.dot(d);
  double B = 2.0 * d.dot(sc);
  double C = sc.dot(sc) - (r * r);
  double disc = (B * B) - (4.0 * A * C);  // disc is the discriminant
  if (disc < 0.0 || A == 0.0) {
    return -1.0;
  }
  double root = std::sqrt(disc);
  double t1 = (-B - root) / (2.0 * A);  // the smaller root
  double t2 = (-B + root) / (2.0 * A);  // the larger root
  if (t1 > 0.0) {
    return t1;
  }
  if (t2 > 0.0) {
    return t2;
  }
  return -1.0;  // both hits are behind the start of the ray
}

Vector3 Sphere::normalAt(const Vector3& point) const {
  return (point - center).normalize();
}
