#include "ray.hpp"

//Point

Point::Point(): coordinates{0, 0, 0, 1}{}
Point::Point(double x, double y, double z): coordinates{x, y, z, 1.0f}{}

//Vector

Vector::Vector(): coordinates(4, 0){}
Vector::Vector(double a, double b, double c): coordinates{a, b, c, 0}{}

Ray::Ray():origin(Point()), direction(getVec(Point(), origin).unit()){}
Ray::Ray(const Point& origin, const Vector& direction):origin(origin), direction(direction.unit()){}

Point Ray::at(double t) const{
    return Point(origin.coordinates[0] + t *direction.coordinates[0],
                origin.coordinates[1] + t *direction.coordinates[1],
                origin.coordinates[2] + t *direction.coordinates[2]);
}