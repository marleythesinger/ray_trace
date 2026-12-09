#include "Scene.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

#include "Plane.hpp"
#include "Sphere.hpp"

Shape& Scene::addSphere(const Vector& center, double radius, const Color& color, double reflectivity) {
    return add<Sphere>(center, radius, color, reflectivity);
} //initialize a sphere

Shape& Scene::addPlane(const Vector& point, const Vector& normal, const Color& color, double reflectivity) {
    return add<Plane>(point, normal, color, reflectivity);
} //initialize a plane

Hit Scene::closestHit(const Ray& ray) const {
    Hit best; 
    for (const auto& shape : shapes) {
        double t = shape->intersect(ray);
        if (t > 0.0 && (!best.found() || t < best.t)) {
            best.shape = shape.get();
            best.t = t;
        }
    }
    return best;
} //we find the closest intersection 


Scene Scene::defaultScene() {
  Scene scene; 
  scene.addPlane(Vector(0, 0, 0), Vector(0, 0, 1), Color(255, 255, 255), 0.0); 
  scene.addSphere(Vector(0.25, 0.45, 0.4), 0.4, Color(255, 255, 0), 0.0); 
  scene.addSphere(Vector(1.0, 1.0, 0.25), 0.25, Color(0, 255, 0), 0.0); 
  scene.addSphere(Vector(0.8, 0.3, 0.15), 0.15, Color(0, 0, 255(, 0.7);
  return scene;
}
//we add a white plane, a red sphere, a blue sphere, and a green sphere

namespace {

std::vector<double> readNumbers(std::istringstream& in, size_t count, 
                                const std::string& keyword, int lineNumber) {
    std::vector<double> values; 
    double v;
    while (in >> v) {
        values.push_back(v); 
    }

    if (!in.eof() || values.size() != count) {
        std::ostringstream msg; 
        msg << "line " << lineNumber << ": '" << keyword << "' expects " << count
            << " number(s), got " << values.size();
        if (!in.eof()) {
            msg << " followed by something that is not a number";
        }
        throw std::runtime_error(msg.str()); 
    }
    return values; 


void checkReflectivity(double refl, int lineNumber) {
    if (refl < 0.0 || refl > 0.0) {
        throw std::runtime_error("line " + std::to_string(lineNumber) + 
                                 ": reflectivity must be between 0 and 1");
    }
}
  
}


Scene Scene::loadFromFile(const std::string& path) {
    std::ifstream file(path); 
    if (!file) {
        throw std::runtime_error("could not open scene file '" + path + "'"):
    

