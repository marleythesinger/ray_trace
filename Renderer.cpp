#include "Renderer.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>

Renderer::Renderer(const Scene& scene) : scene(scene) {}

std::vector<Color> Renderer::render() const {
    std::vector<Color> pixels;
    pixels.reserve(static_cast<size_t>(scene.width) * scene.height);
    for (int py = 0; py < scene.height; ++py) {
        for (int px = 0; px < scene.width; ++px) {
            Ray ray = scene.camera.rayThroughPixel(px, py, scene.width, scene.height);
            pixels.push_back(trace(ray));
        }
    }
    return pixels;
}

bool Renderer::inShadow(const Vector3& point, const Vector3& toLight, double lightDistance) const {
    Ray shadowRay(point + kEpsilon * toLight, toLight);
    Hit blocker = scene.closestHit(shadowRay);
    //objects between the point that are blocking the light gives a shadow 
    return blocker.found() && blocker.t < lightDistance;
}

Color Renderer::trace(const Ray& ray, int depth) const {
    Hit hit = scene.closestHit(ray);
    if (!hit.found()) {
        return scene.background;
    }

    const Shape& o = *hit.shape;
    const Vector3& d = ray.direction;
    Vector3 i = ray.at(hit.t);

    // Normal at the hit point, flipped if needed so it faces the incoming ray
    // so that the plane is lit from both sides 
    Vector3 n = o.normalAt(i);
    if (n.dot(d) > 0.0) {
        n = -n;
    }

    double refl = o.reflectivity;
    Vector3 toLightFull = scene.light.position - i;
    double lightDistance = toLightFull.magnitude();
    Vector3 lt = toLightFull.normalized();

    double a = scene.ambient * (1.0 - refl);
    Color result = a * o.color;

    // A point is shadowed if something blocks the light, or if the surface
    // faces away from the light.
    bool shadowed = n.dot(lt) <= 0.0 || inShadow(i, lt, lightDistance);

    if (!shadowed) {
        result += (1.0 - a) * (1.0 - refl) * std::max(0.0, n.dot(lt)) * o.color;

        Vector3 h = (lt + (1.0 / d.magnitude()) * (-d)).normalized();
        double strength = std::pow(std::max(0.0, h.dot(n)), scene.specularPower);
        result += scene.specular * strength * Color(255, 255, 255);
    }

    if (refl > 0.0 && depth < scene.maxReflections) {
        Vector3 reflectedDir = d.reflect(n).normalized();
        Ray reflected(i + kEpsilon * reflectedDir, reflectedDir);
        Color c = trace(reflected, depth + 1);
        result += (1.0 - a) * refl * c;
    }

    return result;
}

void Renderer::writePPM(const std::string& path, const std::vector<Color>& pixels,
                        int width, int height) {
    std::ofstream out(path, std::ios::binary);
    if (!out) {
        throw std::runtime_error("could not open '" + path + "' for writing");
    }
    out << "P6\n" << width << " " << height << "\n255\n";
    for (const Color& c : pixels) {
        unsigned char rgb[3] = {Color::toByte(c.r), Color::toByte(c.g), Color::toByte(c.b)};
        out.write(reinterpret_cast<const char*>(rgb), 3);
    }
    if (!out) {
        throw std::runtime_error("failed while writing '" + path + "'");
    }
}
