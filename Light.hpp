#pragma once
#include "Vector.h"

class Light {
public: 
  Vector position; 

  explicit Light(const Vector& position = Vector(0.0, -0.5, 1.0))
      : position(position) {}
};
