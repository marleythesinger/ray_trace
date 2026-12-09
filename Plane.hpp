#pragma once
#include "Shape.hpp"

// The idea is that an infinite flat plane is defined by a point and its normal vector.

class Plane : public Shape {
  // inherits color and reflectivity
public:
  Vector3 point;   // point on the plane
  Vector3 normal;  // vector normal to the plane

  Plane(const Vector3& point, const Vector3& normal, const Color& color, double reflectivity);

  double intersect(const Ray& ray) const override;
  Vector3 normalAt(const Vector3& point) const override;
};


