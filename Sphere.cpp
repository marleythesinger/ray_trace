// c++ file for sphere subclass
#include “Sphere.hpp”
#include <cmath>

double Sphere::intersect(Ray ray) {
	const Vector& s = ray.origin;
	const Vector& d = ray.direction;
	const Vector& c = this.center;
	double r = this.radius;
	Vector d2 = 2.0 * d;
	Vector sc = s - c;
	double A = d.dot(d);
	double B = d2.dot(sc);
	double C = sc.dot(sc) - (r * r);
	double disc = (B * B) - (4.0 * A * C);
 // disc is the discriminant
	if (disc < 0.0 || A == 0.0) {
	return -1.0;
	}
	double root = std::sqrt(discriminant); 
	double t1 = (-B + sqrt(disc)) / (2.0 * A);
	double t2 = (-B - sqrt(disc)) / (2.0 * A);
	if (t1 > 0.0) {
		return t1;
	} else if (t2 > 0.0) {
		return t2;
	} else {
		return -1.0;
	}
}
