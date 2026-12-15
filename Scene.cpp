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
  scene.addSphere(Vector(0.25, 0.45, 0.4), 0.4, Color(255, 0, 0), 0.3); 
  scene.addSphere(Vector(1.0, 1.0, 0.25), 0.25, Color(0, 255, 0), 0.0); 
  scene.addSphere(Vector(0.8, 0.3, 0.15), 0.15, Color(0, 0, 255), 0.7);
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
}

void checkReflectivity(double refl, int lineNumber) {
    if (refl < 0.0 || refl > 1.0) {
        throw std::runtime_error("line " + std::to_string(lineNumber) + 
                                 ": reflectivity must be between 0 and 1");
    }
}

}  // namespace


Scene Scene::loadFromFile(const std::string& path) {
    std::ifstream file(path); 
    if (!file) {
        throw std::runtime_error("could not open scene file '" + path + "'");
    }

     Scene scene;
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;  //ignore comments 
        size_t hash = line.find('#');
        if (hash != std::string::npos) {
            line.erase(hash);
        }

        std::istringstream in(line);
        std::string keyword;
        if (!(in >> keyword)) {
            continue;  
        }

        if (keyword == "size") {
            auto v = readNumbers(in, 2, keyword, lineNumber);
            if (v[0] < 1 || v[1] < 1) {
                throw std::runtime_error("line " + std::to_string(lineNumber) +
                                         ": size must be at least 1 x 1");
            }
            scene.width = static_cast<int>(v[0]);
            scene.height = static_cast<int>(v[1]);
        } else if (keyword == "camera") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.camera.position = Vector(v[0], v[1], v[2]);
        } else if (keyword == "light") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.light.position = Vector(v[0], v[1], v[2]);
        } else if (keyword == "ambient") {
            scene.ambient = readNumbers(in, 1, keyword, lineNumber)[0];
        } else if (keyword == "specular") {
            scene.specular = readNumbers(in, 1, keyword, lineNumber)[0];
        } else if (keyword == "specular_power") {
            scene.specularPower = readNumbers(in, 1, keyword, lineNumber)[0];
        } else if (keyword == "max_reflections") {
            scene.maxReflections = static_cast<int>(readNumbers(in, 1, keyword, lineNumber)[0]);
        } else if (keyword == "background") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.background = Color(v[0], v[1], v[2]);
        } else if (keyword == "spooky") {
            // "spooky" turns on Spooky mode
            std::string rest;
            if (in >> rest) {
                scene.spooky = (rest != "0");
            } else {
                scene.spooky = true;
            }
        } else if (keyword == "christmas") {
            // "christmas" turns on Christmas mode,  "christmas 0" turns it off
            std::string rest;
            if (in >> rest) {
                scene.christmas = (rest != "0");
            } else {
                scene.christmas = true;
            }
        } else if (keyword == "birthday") {
            // "birthday" turns on Birthday mode,  "birthday 0" turns it off
            std::string rest;
            if (in >> rest) {
                scene.birthday = (rest != "0");
            } else {
                scene.birthday = true;
            }
        } else if (keyword == "newyear") {
            // "newyear" turns on New Year's mode,  "newyear 0" turns it off
            std::string rest;
            if (in >> rest) {
                scene.newyear = (rest != "0");
            } else {
                scene.newyear = true;
            }
        } else if (keyword == "chinesenewyear") {
            // "chinesenewyear" turns on Chinese New Year mode,  "chinesenewyear 0" turns it off
            std::string rest;
            if (in >> rest) {
                scene.chineseNewYear = (rest != "0");
            } else {
                scene.chineseNewYear = true;
            }
        } else if (keyword == "valentine") {
            // "valentine" turns on Valentine's mode, "valentine 0" turns it off
            std::string rest;
            if (in >> rest) {
                scene.valentine = (rest != "0");
            } else {
                scene.valentine = true;
            }
        } else if (keyword == "valentine_sky") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.valentineSky = Color(v[0], v[1], v[2]);
        } else if (keyword == "valentine_sunset") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.valentineSunset = Color(v[0], v[1], v[2]);
        } else if (keyword == "valentine_heart") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.valentineHeart = Color(v[0], v[1], v[2]);
        } else if (keyword == "cny_sky") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.cnySky = Color(v[0], v[1], v[2]);
        } else if (keyword == "cny_red") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.cnyRed = Color(v[0], v[1], v[2]);
        } else if (keyword == "cny_gold") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.cnyGold = Color(v[0], v[1], v[2]);
        } else if (keyword == "newyear_sky") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.newyearSky = Color(v[0], v[1], v[2]);
        } else if (keyword == "newyear_gold") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.newyearGold = Color(v[0], v[1], v[2]);
        } else if (keyword == "newyear_firework") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.newyearFirework = Color(v[0], v[1], v[2]);
        } else if (keyword == "birthday_sky") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.birthdaySky = Color(v[0], v[1], v[2]);
        } else if (keyword == "birthday_shadow") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.birthdayShadow = Color(v[0], v[1], v[2]);
        } else if (keyword == "birthday_frosting") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.birthdayFrosting = Color(v[0], v[1], v[2]);
        } else if (keyword == "christmas_sky") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.christmasSky = Color(v[0], v[1], v[2]);
        } else if (keyword == "christmas_red") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.christmasRed = Color(v[0], v[1], v[2]);
        } else if (keyword == "christmas_green") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.christmasGreen = Color(v[0], v[1], v[2]);
        } else if (keyword == "spooky_shadow") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.spookyShadow = Color(v[0], v[1], v[2]);
        } else if (keyword == "spooky_sky") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.spookySky = Color(v[0], v[1], v[2]);
        } else if (keyword == "spooky_edge") {
            auto v = readNumbers(in, 3, keyword, lineNumber);
            scene.spookyEdge = Color(v[0], v[1], v[2]);
        } else if (keyword == "sphere") {
            //sphere
            auto v = readNumbers(in, 8, keyword, lineNumber);
            checkReflectivity(v[7], lineNumber);
            scene.addSphere(Vector(v[0], v[1], v[2]), v[3], Color(v[4], v[5], v[6]), v[7]);
        } else if (keyword == "plane") {
            // plane
            auto v = readNumbers(in, 10, keyword, lineNumber);
            checkReflectivity(v[9], lineNumber);
            Vector normal(v[3], v[4], v[5]);
            if (normal.magnitude() == 0.0) {
                throw std::runtime_error("line " + std::to_string(lineNumber) +
                                         ": plane normal cannot be (0, 0, 0)");
            }
            scene.addPlane(Vector(v[0], v[1], v[2]), normal, Color(v[6], v[7], v[8]), v[9]);
        } else {
            throw std::runtime_error("line " + std::to_string(lineNumber) +
                                     ": unknown keyword '" + keyword + "'");
        }
    }

    return scene;
}
