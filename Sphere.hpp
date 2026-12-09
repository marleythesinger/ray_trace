// header file for sphere subclass
#pragma once
#include "Shape.hpp"

class Sphere : public Shape {
  // inherits color and reflectivity
public:
  Vector center;
  double radius;

  Sphere(const Vector3& center, double radius, const Color& color, double reflectivity);

  double intersect(const Ray& ray) const override;
  Vector normalAt(const Vector& point) const override;
};
