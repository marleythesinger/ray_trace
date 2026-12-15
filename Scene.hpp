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

  // Spooky
  bool spooky = false;
  Color spookyShadow{166, 73, 5};  
  Color spookySky{15, 5, 25};      
  Color spookyEdge{36, 8, 66};     

  // Christmas 
  bool christmas = false;
  Color christmasSky{8, 16, 40};       
  Color christmasRed{255, 40, 40};     
  Color christmasGreen{40, 220, 90};   

  // Birthday
  bool birthday = false;
  Color birthdaySky{255, 190, 215};     
  Color birthdayShadow{200, 110, 170};  
  Color birthdayFrosting{255, 255, 255};

  // New Year's 
  bool newyear = false;
  Color newyearSky{8, 8, 30};          
  Color newyearGold{255, 205, 100};   
  Color newyearFirework{255, 70, 170}; 

  // Chinese New Year 
  bool chineseNewYear = false;
  Color cnySky{25, 8, 12};        
  Color cnyRed{220, 25, 30};      
  Color cnyGold{255, 195, 60};    

  // Valentine's 
  bool valentine = false;
  Color valentineSky{70, 30, 110};      
  Color valentineSunset{255, 140, 120}; 
  Color valentineHeart{255, 225, 150};  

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
