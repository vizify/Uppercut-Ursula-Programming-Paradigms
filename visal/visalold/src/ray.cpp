#include "ray.hpp"

Ray::Ray():origin(Point()), direction(getVec(Point(), origin).unit()){}
Ray::Ray(const Point& origin, const Vector& direction):origin(origin), direction(direction.unit()){}

std::ostream& operator<< (std::ostream& out, const Ray& ray) {
        out << "origin: " << ray.origin << " " << "direction: " << ray.direction << endl;
        return out;
}