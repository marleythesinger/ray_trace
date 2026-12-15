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

bool Renderer::inShadow(const Vector& point, const Vector& toLight, double lightDistance) const {
    Ray shadowRay(point + kEpsilon * toLight, toLight);
    Hit blocker = scene.closestHit(shadowRay);
    //objects between the point that are blocking the light gives a shadow 
    return blocker.found() && blocker.t < lightDistance;
}

Color Renderer::trace(const Ray& ray, int depth) const {
    if (scene.spooky) {
        return traceSpooky(ray, depth); //spooky time 
    }
    if (scene.christmas) {
        return traceChristmas(ray, depth); //christmas time
    }
    if (scene.birthday) {
        return traceBirthday(ray, depth); //party time
    }
    if (scene.newyear) {
        return traceNewYear(ray, depth); //countdown time
    }
    if (scene.chineseNewYear) {
        return traceChineseNewYear(ray, depth); //lantern time
    }
    if (scene.valentine) {
        return traceValentine(ray, depth); //love time
    }
    Hit hit = scene.closestHit(ray);
    if (!hit.found()) {
        return scene.background;
    }

    const Shape& o = *hit.shape;
    const Vector& d = ray.direction;
    Vector i = ray.at(hit.t);

    // Normal at the hit point, flipped if needed so it faces the incoming ray
    // so that the plane is lit from both sides 
    Vector n = o.normalAt(i);
    if (n.dot(d) > 0.0) {
        n = -n;
    }

    double refl = o.reflectivity;
    Vector toLightFull = scene.light.position - i;
    double lightDistance = toLightFull.magnitude();
    Vector lt = toLightFull.normalize();

    double a = scene.ambient * (1.0 - refl);
    Color result = a * o.color;

    // A point is shadowed if something blocks the light, or if the surface
    // faces away from the light.
    bool shadowed = n.dot(lt) <= 0.0 || inShadow(i, lt, lightDistance);

    if (!shadowed) {
        result += (1.0 - a) * (1.0 - refl) * std::max(0.0, n.dot(lt)) * o.color;

        Vector h = (lt + (1.0 / d.magnitude()) * (-d)).normalize();
        double strength = std::pow(std::max(0.0, h.dot(n)), scene.specularPower);
        result += scene.specular * strength * Color(255, 255, 255);
    }

    if (refl > 0.0 && depth < scene.maxReflections) {
        Vector reflectedDir = d.reflection(n).normalize();
        Ray reflected(i + kEpsilon * reflectedDir, reflectedDir);
        Color c = trace(reflected, depth + 1);
        result += (1.0 - a) * refl * c;
    }

    return result;
}

Color Renderer::traceSpooky(const Ray& ray, int depth) const {

    const Color& night = scene.spookySky; 
    const Color& ghostOrange = scene.spookyShadow; 
    const Color& ghostPurple = scene.spookyEdge; 

    Hit hit = scene.closestHit(ray); 
    if (!hit.found()) {
        return night;
    }

    const Shape& o = *hit.shape;
    const Vector& d = ray.direction;
    Vector i = ray.at(hit.t);

    Vector n = o.normalAt(i);
    if (n.dot(d) > 0.0) {
        n = -n;
    }

    double refl = o.reflectivity;
    Vector toLightFull = scene.light.position - i;
    double lightDistance = toLightFull.magnitude();
    Vector lt = toLightFull.normalize();
    Vector toEye = (-d).normalize();

    // Drain the color to make it grey
    double gray = (o.color.r + o.color.g + o.color.b) / 3.0;
    Color drained = 0.5 * o.color + 0.5 * Color(gray, gray, gray);

    // Faint ambient light, as usual.
    double a = scene.ambient * (1.0 - refl);
    Color result = a * drained;

    // Invert and diffuse so that it is the brightest where the surface faces away from the light.
    // The side facing the light only gets a faint orange tint.
    double facing = n.dot(lt);
    double away = std::max(0.0, -facing);
    result += (1.0 - a) * (1.0 - refl) * (0.25 + 0.75 * away) * drained;
    result += 0.18 * (1.0 - refl) * std::max(0.0, facing) * ghostOrange;

    // Points that would normally be in shadow glow orange.
    bool blocked = n.dot(lt) > 0.0 && inShadow(i, lt, lightDistance);
    if (blocked) {
        result += 0.55 * ghostOrange;
    }

    // Rim glow
    double edge = 1.0 - std::fabs(n.dot(toEye));
    result += 1.1 * std::pow(edge, 2.0) * ghostPurple;

    // Reflections still work, so mirrors show the spooky world too.
    if (refl > 0.0 && depth < scene.maxReflections) {
        Vector reflectedDir = d.reflection(n).normalize();
        Ray reflected(i + kEpsilon * reflectedDir, reflectedDir);
        Color c = traceSpooky(reflected, depth + 1);
        result += (1.0 - a) * refl * c;
    }

    //  Fog so we blend toward the night sky the farther away the point is.
    double distance = hit.t * d.magnitude();
    double fog = 1.0 - std::exp(-0.25 * distance);
    result = (1.0 - fog) * result + fog * night;

    return result;
} 
//Christmas mode
//snowflakes, balls made to look like baubles, sparkle, candlelight
Color Renderer::traceChristmas(const Ray& ray, int depth) const {
    const Color& sky = scene.christmasSky;
    const Color& lightRed = scene.christmasRed;
    const Color& lightGreen = scene.christmasGreen;
    const Color snow(245, 250, 255);
    const Color gold(255, 200, 90);

    Hit hit = scene.closestHit(ray);
    if (!hit.found()) {
        // split the sky into a grid of little cells and put a white dot in some of them to make snowflakes 
        Vector dir = ray.direction.normalize();
        double u = std::atan2(dir.x, dir.y) * 60.0;
        double v = dir.z * 60.0;
        double cu = std::floor(u);
        double cv = std::floor(v);
        double h = std::sin(cu * 12.9898 + cv * 78.233) * 43758.5453;
        h = h - std::floor(h);
        if (h > 0.85) {
            double du = u - cu - 0.5;
            double dv = v - cv - 0.5;
            if (du * du + dv * dv < 0.06) {
                return snow;
            }
        }
        return sky;
    }

    const Shape& o = *hit.shape;
    const Vector& d = ray.direction;
    Vector i = ray.at(hit.t);

    Vector n = o.normalAt(i);
    if (n.dot(d) > 0.0) {
        n = -n;
    }

    double refl = o.reflectivity;
    Vector toLightFull = scene.light.position - i;
    double lightDistance = toLightFull.magnitude();
    Vector lt = toLightFull.normalize();
    Vector toEye = (-d).normalize();

    double snowAmount = std::clamp((n.z - 0.35) / 0.3, 0.0, 1.0);
    Color base = (1.0 - snowAmount) * o.color + snowAmount * snow;
    double shine = refl * (1.0 - snowAmount);  // snow isn't shiny

    // Ambient light
    double a = scene.ambient * (1.0 - shine);
    Color result = a * base;

    bool shadowed = n.dot(lt) <= 0.0 || inShadow(i, lt, lightDistance);
    if (!shadowed) {
        // diffuse light tinted gold.
        double diffuse = (1.0 - a) * (1.0 - shine) * std::max(0.0, n.dot(lt));
        result += diffuse * Color(base.r * 1.0, base.g * 0.92, base.b * 0.8);

        // Gold sparkle
        Vector h = (lt + toEye).normalize();
        double strength = std::pow(std::max(0.0, h.dot(n)), scene.specularPower);
        result += scene.specular * strength * gold;
    }

    //  String lights
    double edge = 1.0 - std::fabs(n.dot(toEye));
    if (edge > 0.5) {
        double band = (edge - 0.5) / 0.5;              
        double s = std::sin(14.0 * (i.x + i.y + i.z));  // alternates between bulbs
        const Color& bulb = s > 0.0 ? lightRed : lightGreen;
        double glow = std::fabs(s) * band * (1.0 - snowAmount);
        result += 1.7 * glow * bulb;
    }

    // shiny ornaments 
    if (shine > 0.0 && depth < scene.maxReflections) {
        Vector reflectedDir = d.reflection(n).normalize();
        Ray reflected(i + kEpsilon * reflectedDir, reflectedDir);
        Color c = traceChristmas(reflected, depth + 1);
        result += (1.0 - a) * shine * c;
    }

    return result;
}


//In honor of my dad's and my partner's birthdays coming up, 
//...we have a birthday party!
namespace {

// Six sprinkle colors
const Color kPartyColors[6] = {
    Color(255, 70, 120), Color(255, 190, 40), Color(80, 200, 255),
    Color(120, 230, 100), Color(190, 110, 255), Color(255, 255, 255)};

double partyRandom(double a, double b, double c) {
    double h = std::sin(a * 12.9898 + b * 78.233 + c * 37.719) * 43758.5453;
    return h - std::floor(h);
}

}  // namespace

Color Renderer::traceBirthday(const Ray& ray, int depth) const {
    const Color& sky = scene.birthdaySky;
    const Color& shadowTint = scene.birthdayShadow;
    const Color& frosting = scene.birthdayFrosting;

    Hit hit = scene.closestHit(ray);
    if (!hit.found()) {
        // we use the same way we made snow to make confettis, but 
        //instead of filling up with white we fill them with the party colors. 
        Vector dir = ray.direction.normalize();
        double u = std::atan2(dir.x, dir.y) * 45.0;
        double v = dir.z * 45.0;
        double cu = std::floor(u);
        double cv = std::floor(v);
        if (partyRandom(cu, cv, 1.0) > 0.8) {
            double du = std::fabs(u - cu - 0.5);
            double dv = std::fabs(v - cv - 0.5);
            if (du < 0.22 && dv < 0.22) {
                int pick = static_cast<int>(partyRandom(cu, cv, 2.0) * 6.0) % 6;
                return kPartyColors[pick];
            }
        }
        return sky;
    }

    const Shape& o = *hit.shape;
    const Vector& d = ray.direction;
    Vector i = ray.at(hit.t);

    Vector n = o.normalAt(i);
    if (n.dot(d) > 0.0) {
        n = -n;
    }

    double refl = o.reflectivity;
    Vector toLightFull = scene.light.position - i;
    double lightDistance = toLightFull.magnitude();
    Vector lt = toLightFull.normalize();
    Vector toEye = (-d).normalize();

    // base color is the frosting
    Color base = 0.6 * o.color + 0.4 * frosting;

    const double cell = 0.025;
    double cx = std::floor(i.x / cell + 0.5);
    double cy = std::floor(i.y / cell + 0.5);
    double cz = std::floor(i.z / cell + 0.5);
    if (partyRandom(cx, cy, cz) > 0.75) {
        Vector center(cx * cell, cy * cell, cz * cell);
        if ((i - center).magnitude() < 0.4 * cell) {
            int pick = static_cast<int>(partyRandom(cx, cy, cz + 7.0) * 6.0) % 6;
            base = kPartyColors[pick];
        }
    }

    // Ambient light
    double a = scene.ambient * (1.0 - refl);
    Color result = a * base;

    bool shadowed = n.dot(lt) <= 0.0 || inShadow(i, lt, lightDistance);
    if (shadowed) {
        // Pink shadows.
        result += 0.25 * (1.0 - refl) * shadowTint;
    } else {
        // Diffuse light
        result += (1.0 - a) * (1.0 - refl) * std::max(0.0, n.dot(lt)) * base;

        // Balloon shine
        Vector h = (lt + toEye).normalize();
        double strength = std::pow(std::max(0.0, h.dot(n)), scene.specularPower * 1.5);
        result += 0.8 * strength * Color(255, 255, 255);
    }

    // reflection
    if (refl > 0.0 && depth < scene.maxReflections) {
        Vector reflectedDir = d.reflection(n).normalize();
        Ray reflected(i + kEpsilon * reflectedDir, reflectedDir);
        Color c = traceBirthday(reflected, depth + 1);
        result += (1.0 - a) * refl * c;
    }

    return result;
}
//New Year's Eve Party obvi 
namespace {

double newYearRandom(double a, double b, double c) {
    double h = std::sin(a * 12.9898 + b * 78.233 + c * 37.719) * 43758.5453;
    return h - std::floor(h);
}

}  // namespace

Color Renderer::traceNewYear(const Ray& ray, int depth) const {
    const Color& sky = scene.newyearSky;
    const Color& gold = scene.newyearGold;
    const Color& firework = scene.newyearFirework;
    const Color silver(225, 230, 255);

    Hit hit = scene.closestHit(ray);
    if (!hit.found()) {
        // fireworks circles with splits in them 
        Vector dir = ray.direction.normalize();
        double u = std::atan2(dir.x, dir.y) * 6.0;
        double v = dir.z * 6.0;
        double cu = std::floor(u);
        double cv = std::floor(v);
        Color result = sky;
        if (newYearRandom(cu, cv, 1.0) > 0.3) {
            // how big the spark is 
            double ox = cu + 0.4 + 0.2 * newYearRandom(cu, cv, 2.0);
            double oy = cv + 0.4 + 0.2 * newYearRandom(cu, cv, 3.0);
            double radius = 0.28 + 0.1 * newYearRandom(cu, cv, 4.0);
            double pick = newYearRandom(cu, cv, 5.0);
            const Color& sparkColor = pick < 0.5 ? firework : (pick < 0.8 ? gold : silver);

            double dx = u - ox;
            double dy = v - oy;
            double r = std::sqrt(dx * dx + dy * dy) / radius;  // 0 at the center, 1 at the edge
            if (r < 1.0) {
                // 14 lines radiating from the center 
                const double spokes = 14.0;
                double angle = std::atan2(dy, dx) / 6.2832 * spokes;
                double offSpoke = std::fabs(angle - std::round(angle));
        
                bool onDot = std::fmod(r * 9.0, 1.0) < 0.55;
                if (offSpoke < 0.15 && onDot && r > 0.12) {
                    result += (1.0 - 0.6 * r) * sparkColor;
                }
                // A soft glow in the middle of the burst.
                result += 0.35 * std::max(0.0, 1.0 - r * 2.5) * sparkColor;
            }
        }
        return result;
    }

    const Shape& o = *hit.shape;
    const Vector& d = ray.direction;
    Vector i = ray.at(hit.t);

    Vector n = o.normalAt(i);
    if (n.dot(d) > 0.0) {
        n = -n;
    }

    double refl = o.reflectivity;
    Vector toLightFull = scene.light.position - i;
    double lightDistance = toLightFull.magnitude();
    Vector lt = toLightFull.normalize();
    Vector toEye = (-d).normalize();

    Color base = o.color;

    // midnight 
    double a = 0.5 * scene.ambient * (1.0 - refl);
    Color result = a * base;

    bool shadowed = n.dot(lt) <= 0.0 || inShadow(i, lt, lightDistance);
    if (!shadowed) {
        // Diffuse light, it's dimmer because it is midnight 
        double diffuse = (1.0 - a) * (1.0 - refl) * std::max(0.0, n.dot(lt));
        result += 0.75 * diffuse * base;

        // Gold shine similar to the Christmas mode 
        Vector h = (lt + toEye).normalize();
        double strength = std::pow(std::max(0.0, h.dot(n)), scene.specularPower * 2.0);
        result += 0.9 * strength * gold;
    }

    //Glitter
    const double cell = 0.012;
    double cx = std::floor(i.x / cell + 0.5);
    double cy = std::floor(i.y / cell + 0.5);
    double cz = std::floor(i.z / cell + 0.5);
    if (newYearRandom(cx, cy, cz) > 0.9) {
        Vector center(cx * cell, cy * cell, cz * cell);
        if ((i - center).magnitude() < 0.35 * cell) {
            bool isGold = newYearRandom(cx, cy, cz + 4.0) > 0.5;
            //fade out distance 
            double near = std::exp(-1.5 * hit.t * d.magnitude());
            result += near * (shadowed ? 0.5 : 1.0) * (isGold ? gold : silver);
        }
    }

    //we don't want everything to glow so we clamp the shine to just the glitter 
    double edge = 1.0 - std::fabs(n.dot(toEye));
    double notFloor = 1.0 - std::clamp((n.z - 0.8) / 0.15, 0.0, 1.0);
    result += 0.7 * std::pow(edge, 3.0) * notFloor * firework;

    
    if (refl > 0.0 && depth < scene.maxReflections) {
        Vector reflectedDir = d.reflection(n).normalize();
        Ray reflected(i + kEpsilon * reflectedDir, reflectedDir);
        Color c = traceNewYear(reflected, depth + 1);
        result += (1.0 - a) * refl * c;
    }

    return result;
}

//Chinese New Year since I never get to celebrate anymore :(
namespace {

double cnyRandom(double a, double b, double c) {
    double h = std::sin(a * 12.9898 + b * 78.233 + c * 37.719) * 43758.5453;
    return h - std::floor(h);
}

}  // namespace

Color Renderer::traceChineseNewYear(const Ray& ray, int depth) const {
    const Color& sky = scene.cnySky;
    const Color& red = scene.cnyRed;
    const Color& gold = scene.cnyGold;

    Hit hit = scene.closestHit(ray);
    if (!hit.found()) {
        // make lanterns 
        Vector dir = ray.direction.normalize();
        double u = std::atan2(dir.x, dir.y) * 6.0;
        double v = dir.z * 6.0;
        double cu = std::floor(u);
        double cv = std::floor(v);
        Color result = sky;
        if (cnyRandom(cu, cv, 1.0) > 0.35) {
            double size = 0.75 + 0.25 * cnyRandom(cu, cv, 2.0);

            double x = (u - cu - 0.5) / size;
            double y = (v - cv - 0.55) / size;

            // an oval for the body. We want the body to be the thickest and the tails to be thinner 
            double body = (x * x) / (0.30 * 0.30) + (y * y) / (0.24 * 0.24);
            if (body < 1.0) {
                // mimic how real lights work with the body glowing the most 
                double inner = 1.0 - body;
                Color c = (0.55 + 0.6 * inner) * red + (0.35 * inner * inner) * gold;
                // ribs of the lantern are not as shiny 
                double ribs = std::fabs(std::sin(x / 0.30 * 4.7));
                if (ribs < 0.15) {
                    c = 0.7 * c;
                }
                return c;
            }
            // Gold caps on the top and bottom.
            bool cap = std::fabs(x) < 0.14 && std::fabs(std::fabs(y) - 0.245) < 0.035;
            if (cap) {
                return gold;
            }
            // A gold tassel hanging below.
            if (std::fabs(x) < 0.012 && y < -0.29 && y > -0.42) {
                return gold;
            }
            // A red glow around the lantern.
            double glow = std::max(0.0, 1.0 - (body - 1.0) / 2.5);
            result += 0.35 * glow * glow * red;
        }
        return result;
    }

    const Shape& o = *hit.shape;
    const Vector& d = ray.direction;
    Vector i = ray.at(hit.t);

    Vector n = o.normalAt(i);
    if (n.dot(d) > 0.0) {
        n = -n;
    }

    double refl = o.reflectivity;
    Vector toLightFull = scene.light.position - i;
    double lightDistance = toLightFull.magnitude();
    Vector lt = toLightFull.normalize();
    Vector toEye = (-d).normalize();

    Color base = o.color;
//firecrackers, basically confetti but red, rectangles 
    if (n.z > 0.9) {
        const double cell = 0.05;
        double cx = std::floor(i.x / cell);
        double cy = std::floor(i.y / cell);
        if (cnyRandom(cx, cy, 3.0) > 0.6) {
            double angle = 6.2832 * cnyRandom(cx, cy, 4.0);
            double px = i.x / cell - cx - 0.5;
            double py = i.y / cell - cy - 0.5;
            double along = px * std::cos(angle) + py * std::sin(angle);
            double across = -px * std::sin(angle) + py * std::cos(angle);
            if (std::fabs(along) < 0.28 && std::fabs(across) < 0.12) {
            //slightly different red 
                base = (0.8 + 0.3 * cnyRandom(cx, cy, 5.0)) * red;
            }
        }
    }

    double a = scene.ambient * (1.0 - refl);
    Color result = a * base;

    bool shadowed = n.dot(lt) <= 0.0 || inShadow(i, lt, lightDistance);
    if (!shadowed) {
        //red lantern lights 
        double diffuse = (1.0 - a) * (1.0 - refl) * std::max(0.0, n.dot(lt));
        result += 0.85 * diffuse * Color(base.r * 1.0, base.g * 0.75, base.b * 0.6);

        
        Vector h = (lt + toEye).normalize();
        double strength = std::pow(std::max(0.0, h.dot(n)), scene.specularPower * 1.5);
        result += 0.8 * strength * gold;
    }

    // we don't want the floor to glow that would be creepy 
    double edge = 1.0 - std::fabs(n.dot(toEye));
    double notFloor = 1.0 - std::clamp((n.z - 0.8) / 0.15, 0.0, 1.0);
    result += 0.6 * std::pow(edge, 3.0) * notFloor * gold;


    if (refl > 0.0 && depth < scene.maxReflections) {
        Vector reflectedDir = d.reflection(n).normalize();
        Ray reflected(i + kEpsilon * reflectedDir, reflectedDir);
        Color c = traceChineseNewYear(reflected, depth + 1);
        result += (1.0 - a) * refl * c;
    }

    return result;
}


//Valentines because I wanted to add heart as a shape but I didn't know how to work the 3D
//version out in time so...oh well. Logically it is a cube with semicircles on both sides but
//it looked like mickey mouse

namespace {


// define the heart with the curve (x^2 + y^2 - 1)^3 = x^2 y^3. 
double heartCurve(double x, double y) {
    double a = x * x + y * y - 1.0;
    return a * a * a - x * x * y * y * y;
}

}  // namespace

Color Renderer::traceValentine(const Ray& ray, int depth) const {
    const Color& skyTop = scene.valentineSky;
    const Color& horizon = scene.valentineSunset;
    const Color& sun = scene.valentineHeart;

    //puts the heart in the background near the sunset 
    const double sunAngle = 0.12;   
    const double sunHeight = 0.07;  
    const double sunSize = 0.055;
    Vector toSun = Vector(std::sin(sunAngle), std::cos(sunAngle), sunHeight).normalize();

    Hit hit = scene.closestHit(ray);
    if (!hit.found()) {
        Vector dir = ray.direction.normalize();
        // color the sky from horizon to the top 
        double up = std::clamp(dir.z / 0.5, 0.0, 1.0);
        Color sky = (1.0 - up) * horizon + up * skyTop;

        double x = (std::atan2(dir.x, dir.y) - sunAngle) / sunSize;
        double y = (dir.z - sunHeight) / sunSize;
        if (heartCurve(x, y) < 0.0) {
            return sun;
        }
        // glow near the sun
        double distance = std::sqrt(x * x + y * y);
        double glow = std::exp(-distance * 0.35);
        return sky + 0.6 * glow * sun;
    }

    const Shape& o = *hit.shape;
    const Vector& d = ray.direction;
    Vector i = ray.at(hit.t);

    Vector n = o.normalAt(i);
    if (n.dot(d) > 0.0) {
        n = -n;
    }

    double refl = o.reflectivity;
    Vector toLightFull = scene.light.position - i;
    double lightDistance = toLightFull.magnitude();
    Vector lt = toLightFull.normalize();
    Vector toEye = (-d).normalize();

    Color base = o.color;

    //purple ambient 
    double a = scene.ambient * (1.0 - refl);
    Color result = a * Color(base.r * 0.9, base.g * 0.8, base.b * 1.0);

    bool shadowed = n.dot(lt) <= 0.0 || inShadow(i, lt, lightDistance);
    if (shadowed) {
        //purple shadow 
        result += 0.15 * (1.0 - refl) * skyTop;
    } else {
        // sunset golden hour 
        double diffuse = (1.0 - a) * (1.0 - refl) * std::max(0.0, n.dot(lt));
        result += 0.9 * diffuse * Color(base.r * 1.0, base.g * 0.82, base.b * 0.75);

        Vector h = (lt + toEye).normalize();
        double strength = std::pow(std::max(0.0, h.dot(n)), scene.specularPower);
        result += scene.specular * strength * Color(255, 215, 200);
    }

    // Backlight, again we don't want the floor to glow 
    double edge = 1.0 - std::fabs(n.dot(toEye));
    double facingSun = std::max(0.0, n.dot(toSun));
    double notFloor = 1.0 - std::clamp((n.z - 0.8) / 0.15, 0.0, 1.0);
    result += 0.9 * std::pow(edge, 2.0) * (0.3 + 0.7 * facingSun) * notFloor * sun;

    if (refl > 0.0 && depth < scene.maxReflections) {
        Vector reflectedDir = d.reflection(n).normalize();
        Ray reflected(i + kEpsilon * reflectedDir, reflectedDir);
        Color c = traceValentine(reflected, depth + 1);
        result += (1.0 - a) * refl * c;
    }

    return result;
}

void Renderer::writePPM(const std::string& path, const std::vector<Color>& pixels, int width, int height) {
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

