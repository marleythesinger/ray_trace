#pragma once

#include <string>
#include <vector>

#include "Color.hpp"
#include "Ray.hpp"
#include "Scene.hpp"


class Renderer {
public:
    explicit Renderer(const Scene& scene);

    //renders pixels
    std::vector<Color> render() const;

    /// Color seen along `ray`; `depth` is how many reflections deep we are.
    Color trace(const Ray& ray, int depth = 0) const;

    /// Writes pixels to a binary p6 image file 
    static void writePPM(const std::string& path, const std::vector<Color>& pixels,
                         int width, int height);

private:
    const Scene& scene;

    //we don't want rays that start on a surface to hit that same surface
    static constexpr double kEpsilon = 1e-6;

    /// ==True, then something blocks the path from 'point' to the light.
    bool inShadow(const Vector& point, const Vector& toLight, double lightDistance) const;
     //spooky == True
    Color traceSpooky(const Ray& ray, int depth) const;
    //christmas == True
    Color traceChristmas(const Ray& ray, int depth) const;
    //birthday == True
    Color traceBirthday(const Ray& ray, int depth) const;
    //newyear == True
    Color traceNewYear(const Ray& ray, int depth) const;
    //chineseNewYear == True
    Color traceChineseNewYear(const Ray& ray, int depth) const;
    //valentine == True
    Color traceValentine(const Ray& ray, int depth) const;
};
