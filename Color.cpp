// Color: we will use RGB colors, which are defined by 3 values r, g, and b, which tell us the intensity of red, green, and blue, respectively, of a pixel. Each value can take values in [0, 255]. We represent colors by a tuple of the 3 values, (r, g, b).

#include "Color.hpp"

#include <algorithm>
#include <cmath>

Color::Color() : r(0.0), g(0.0), b(0.0) {}
Color::Color(double r, double g, double b) : r(r), g(g), b(b) {}

Color Color::operator*(double s) const {
  return Color(r * s, g * s, b * s);
}

Color Color::operator+(const Color& other) const {
  return Color(r + other.r, g + other.g, b + other.b);
}

Color& Color::operator+=(const Color& other) {
  r += other.r;
  g += other.g;
  b += other.b;
  return *this;
}

unsigned char Color::toByte(double channel) {
  double clamped = std::clamp(channel, 0.0, 255.0);
  return static_cast<unsigned char>(std::lround(clamped));
}

Color operator*(double s, const Color& c) {
  return c * s;
}
