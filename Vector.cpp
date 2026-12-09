#include "Vector.hpp"

#include <cmath>
#include <ostream>

// C++ file for vector class
Vector::Vector(): x(0.0), y(0.0), z(0.0) {}

Vector::Vector(double x, double y, double z): x(x), y(y), z(z) {}

Vector Vector::operator+(const Vector& other) const { //Additon 
  return Vector(x + other.x, y + other.y, z + other.z); 
}


Vector Vector::operator-(const Vector& other) const { //Subtraction
  return Vector(x - other.x, y - other.y, z - other.z); 
}


Vector Vector::operator*(double s) const {  //Scaling
  return Vector(s * x, s * y, s * z);
}

Vector Vector::operator/(double s) const { //Dividing
  return Vector(x / s, y / s, z / s); 
}



Vector Vector::operator-() const {
	Vector newVector;
	newVector.x = 0 - x;
	newVector.y = 0 - y;
	newVector.z = 0 - z;
	return newVector;
} //negate 

Vector3 operator*(double s, const Vector3& v) {  // s * v
  return v * s;
}


double Vector::dot(const Vector& other) const {
	double product = (x * other.x) + (y * other.y) + (z * other.z);
	return product;
}

double Vector::magnitude() const {
	return std::sqrt(dot(*this)); 
}

Vector Vector::projection(const Vector& other) const {
    double numerator = dot(other);
    double denominator = other.dot(other);
    double scalar = numerator / denominator;
    return other * scalar;
}

Vector Vector::reflection(const Vector& normal) const {
	Vector nProj = projection(normal);
	return *this - 2 * nProj;
}

Vector Vector::normalize() const {
	double mag = magnitude();
	if (mag == 0.0) {
		return Vector();
	}
	return *this  * (1 / mag);
}

