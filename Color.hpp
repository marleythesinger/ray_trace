#pragma once

class Color {
public:
  double r;
  double g;
  double b;

  Color();                                  // black, the absence of color hehe
  Color(double r, double g, double b);

  Color operator+(const Color& other) const;  // additive light
  Color& operator+=(const Color& other);      // in-place addition
  Color operator*(double s) const;            // scaling

  static unsigned char toByte(double channel);  // clamp the values to 0-255
};

Color operator*(double s, const Color& c);  // scaling with the number on the left


