#ifndef GET_HPP
#define GET_HPP
#include "screen.hpp"
#include "pointvec.hpp"

Vector getVec(Point a, Point b);

Vector getViewDirection(const Point& intersection, const Point& rayOrigin);

Vector getRayDir(const Point& observer, const Point& screenPosition);



#endif