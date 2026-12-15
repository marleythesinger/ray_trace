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
  const Shape* shape = nullptr;  // if it hits nothing
  double t = -1.0;               // track the time of the hit along the ray

  bool found() const { return shape != nullptr; }
};

class Scene {
public:
  int width = 512;  // dimension of the image
  int height = 512;

  Camera camera{Vector(0.5, -1.0, 0.5)};  // viewpoint
  Light light{Vector(0.0, -0.5, 1.0)};    // light

  // lighting settings
  double ambient = 0.2;
  double specular = 0.5;
  double specularPower = 8;
  int maxReflections = 6;
  Color background{135, 206, 235};

  // Spooky alternate reality
  bool spooky = false;
  Color spookyShadow{166, 73, 5};  // color that shadows glow in spooky mode
  Color spookySky{15, 5, 25};      // night sky and fog color in spooky mode
  Color spookyEdge{36, 8, 66};     // ghost outline color in spooky mode

  // Finally we can add the shapes we've been working so hard on
  Shape& addSphere(const Vector& center, double radius, const Color& color, double reflectivity);
  Shape& addPlane(const Vector& point, const Vector& normal, const Color& color, double reflectivity);

  template <typename T, typename... Args>
  T& add(Args&&... args) {  // add any kind of shape, constructed in place.
    auto shape = std::make_unique<T>(std::forward<Args>(args)...);

    T& ref = *shape;
    shapes.push_back(std::move(shape));
    return ref;
  }

  const std::vector<std::unique_ptr<Shape>>& getShapes() const {
    return shapes;
  }

  Hit closestHit(const Ray& ray) const;

  static Scene defaultScene();

  static Scene loadFromFile(const std::string& path);

private:
  std::vector<std::unique_ptr<Shape>> shapes;
};
