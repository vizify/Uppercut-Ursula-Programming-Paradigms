#ifndef RAY_HPP
#define RAY_HPP

#include "screen.hpp"
#include "pointvec.hpp"

struct Ray{

    Point origin;
    Vector direction;

    Ray();
    Ray(const Point& origin, const Vector& direction);
    
    Point at(double t) const; //calculates the point on the ray at a given parameter t
};

#endif