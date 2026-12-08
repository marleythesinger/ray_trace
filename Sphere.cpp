// c++ file for sphere subclass
#include “Sphere.hpp”
#include <cmath>

double Sphere::intersect(Ray ray) {
	Vector s = ray.origin;
	Vector d = ray.direction;
	Vector c = this.center;
	double r = this.radius;
	Vector d2 = 2 * d;
	Vector sc = s - c;
	double A = d.dot(d);
	double B = d2.dot(sc);
	double C = sc.dot(sc) - (r * r);
	double disc = (B * B) - (4 * A * C);
	if (disc < 0) {
		return -1;
	}
	double t1 = -B + sqrt(disc / (2 * A));
	double t2 = -B - sqrt(disc / (2 * A));
	if (t1 > t2) {
		return t2;
	} else {
		return t1;
	}
}
