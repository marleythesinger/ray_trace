#pragma once
#include "Vector.hpp"

class Camera {
public: 
  Vector position;

  explicit Camera(const Vector& position = Vector(0.5, -1.0, 0.5)); 
