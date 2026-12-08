#pragma once
#include "Shape.hpp"

//The idea is that an infinite flat plane is defined by a point and its normal vector. 

class Plane : public Shape {
public: 
  Vector point; 
  Vector normal;

  Plane(const Vector& point, const Vector& normal, const Color& color, double reflectivity);

  double intersect(const Ray& ray) const override; 
  Vector normalAt(const Vector& point) const override; 
}; 
