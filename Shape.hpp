#pragma once
#include "Vector.hpp"
#include "Color.hpp"
#include "Ray.hpp"

class Shape {
public: 
  Color color:
  double reeflectivity; 

  Shape(const Color& color, double reflectivity)
      : color(color), reflectivity(reflectivity) {} //for all shapes

  virtual ~Shape() = default; 

  virtual double intersect(const Ray& ray) const = 0; 

  virtual Vector normalAt(const Vector& point) const = 0;
};
