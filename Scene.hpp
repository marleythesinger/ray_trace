#pragma once

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Camera.hpp"
#include "Color.hpp"
#include "Light.hpp"
#include "Ray.hpp"
#include "Shape.hpp"

struct Hit {
  const Shape* shape = nullptr; //if it hits nothing
  double t = -1.0; //track the time of the hit along the ray

  bool found() const {return shape != nullptr; }
};

class Scene {
public: 
    int width = 512;  //dimension of the image
    int height = 512; 

Camera camera{Vector(0.5, -1.0, 0.5)}; //viewpoint
Light light{Vector(0.0, -0.5, 1.0)}; //light

