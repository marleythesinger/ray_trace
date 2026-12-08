#include "Camera.hpp"

Camera::Camera(const Vector& position) : position(position) {}

Vector Camera::screenPoint(int px, int py, int width, int height) {
    double w = static_cast<double>(width);
    return Vector(px / w, 0.0, (height - py) / w); 
}

Ray Camera::rayThroughPixel(int px, int py, int width, int height) const {
  Vector p = screenPoint(px, py, width, height);
  return Ray(position, p-position);
}
