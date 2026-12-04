// Color: we will use RGB colors, which are defined by 3 values r, g, and b, which tell us the intensity of red, green, and blue, respectively, of a pixel. Each value can take values in [0, 255]. We represent colors by a tuple of the 3 values, (r, g, b).

#include "Vector.hpp"

#include <cmath>
#include <ostream>

Color::Color() : r(0.0), g(0.0), b(0.0) {}
Color::Color(double r, double g, double b): r(r), g(g), b(b) {}

Color operator*(double s) const {
	Color newColor;
	newColor.r = r * s;
	newColor.g = g * s;
	newColor.b = b * s;
	return newColor;
}

Color Color: operator/(double s) const {
return Color(r / s, g / s, b / s); // Dividing
}

Color operator+(const Color& other) const {
	Color newColor;
	newColor.r = r + other.r;
	newColor.g = g + other.g;
	newColor.b = b + other.b;
	return newColor;
}
