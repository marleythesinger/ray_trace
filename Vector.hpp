// header for vector class
#pragma once
#include <iosfwd>

class Vector {
public:
	double x; 			// x position
	double y; 			// y position
	double z;			// z position
	
	Vector();
	Vector(double x, double y, double z);

Vector operator+(const Vector& other) const; //Addition component-wise
Vector operator-(const Vector& other) const; //Subtraction component-wise
Vector operator-() const; //Negation 
Vector operator*(double s) const; //scalar multiplication component-wise
Vector operator/(double s) const; //Dividing by a constant

double dot(const Vector& other) const; //dot product
double magnitude() const; //magnitude
Vector projection(const Vector& other) const; //projection
Vector reflection(const Vector& normal) const; //reflection 
Vector normalize() const; //normalize 
};

Vector operator*(double s, const Vector& v);

