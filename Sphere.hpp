// header file for sphere subclass
#pragma once

class Sphere : public Shape {
	// inherits color and reflectivity
private:
	double radius;
	Vector center;
public:
	double intersect(Ray);
};
