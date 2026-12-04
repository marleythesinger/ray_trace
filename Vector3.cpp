#include "Vector.h"

#include <cmath>
#include <ostream>

Vector::Vector(): x(0.0), y(0.0), z(0.0) 

Vector::Vector(double x, double y, double z): x(x), y(y), z(z) {}

Vector Vector::operator+(const Vector& other) const {
  return Vector(x + other.x, y + other.y, z + other.z); 
}


Vector Vector::operator-(const Vector& other) const {
  return Vector(x - other.x, y - other.y, z - other.z); 
}


Vector Vector::operator*(double s) const {
  return Vector(s * x, s * y, s * z):
}

Vector Vector: operator/(double s) const {
  return Vector(x / s, y / s, z / s); 
}


// C++ file for vector class

Vector operator+(const Vector& other) const {
	Vector newVector;
	newVector.x = x + other.x;
	newVector.y = y + other.y;
	newVector.z = z + other.z;
	return newVector;
}

Vector operator-(const Vector& other) const {
	Vector newVector;
	newVector.x = x - other.x;
	newVector.y = y - other.y;
	newVector.z = z - other.z;
	return newVector;
}

Vector operator-() const {
	Vector newVector;
	newVector.x = 0 - x;
	newVector.y = 0 - y;
	newVector.z = 0 - z;
	return newVector;
}

Vector operator*(double s) const {
	Vector newVector;
	newVector.x = x * s;
	newVector.y = y * s;
	newVector.z = z * s;
	return newVector;
}

Vector operator/(double s) const {
	Vector newVector;
	newVector.x = x / s;
    newVector.y = y / s;
    newVector.z = z / s;
    return newVector;
}

double dot(const Vector& other) const {
	double product = (x * other.x) + (y * other.y) + (z * other.z);
	return product;
}

double magnitude() const {
	return std::sqrt(dot(*this)); 

	product = dot(this);
	double magnitude = sqrt(product);
	return magnitude;
}

Vector projection(const Vector& other) const {
    Vector newVector;
    double numerator = dot(other);
    double denominator = other.dot(other);
    double scalar = numerator / denominator;
    newVector = scalar * this;
    return newVector;
}

Vector reflection(const Vector& normal) const {
	Vector reflection;
	nProj = normal.projection(this);
	return this - (2 * nProj);
}

Vector normalize() const {
	newVector;
	double mag = magnitude();
	double scalar = 1 / mag;
	newVector = scalar * this;
	return newVector;
}

