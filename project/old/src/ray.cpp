#include "ray.hpp"

Ray::Ray():origin(Point()), direction(getVec(Point(), origin).unit()){}
Ray::Ray(const Point& origin, const Vector& direction):origin(origin), direction(direction.unit()){}

Point Ray::at(double t) const{
    return Point(origin.coordinates[0] + t *direction.coordinates[0],
                origin.coordinates[1] + t *direction.coordinates[1],
                origin.coordinates[2] + t *direction.coordinates[2]);
}