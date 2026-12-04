#pragma once
#include "Vector.h"

class Ray {
public: 
  Vector origin;
  Vector direction; 

  Ray(const Vector& origin, const Vector& direction); 
//Position: origin + t * position
  Vector at(double t) const;
};
