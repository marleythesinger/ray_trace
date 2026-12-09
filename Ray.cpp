#include "Ray.hpp"

Ray::Ray(const Vector& origin, const Vector& direction)
    : origin(origin), direction(direction) {}

Vector Ray::at(double t) const {
  return origin + t * direction; 
}
