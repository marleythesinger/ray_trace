// header file for sphere subclass
#pragma once
#include "Shape.hpp"

class Sphere : public Shape {
  // inherits color and reflectivity
public:
  Vector3 center;
  double radius;

  Sphere(const Vector3& center, double radius, const Color& color, double reflectivity);

  double intersect(const Ray& ray) const override;
  Vector3 normalAt(const Vector3& point) const override;
};
