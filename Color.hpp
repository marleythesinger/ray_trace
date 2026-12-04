#pragma once
class Color {
public: 
  double r;
  double g;   
  double b;
}

Color(); //black the absence of color hehe
Color(double r, double g, double b);

Color Color::operator*(double s) const {
  return Color(s * r, s * g, s * b);
} //additive 

Color operator*(double s, const Color& c) {
  return s * c; 
} //scaling
Color operator+=(const Color& other); //in-place addition
static unsigned char toByte(double channel); //clamp the values



