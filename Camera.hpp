#pragma once
#include "Vector.hpp"
#include "Ray.hpp" 

class Camera {
public: 
  Vector position;

  explicit Camera(const Vector& position = Vector(0.5, -1.0, 0.5)); 

  static Vector screenPoint(int px, int py, int width, int height); //point on the screen for image pixel. 

  Ray rayThroughPixel(int px, int py, int width, int height) const; //ray that goes from the camera through the actual image pixel (px, py)
}; 
