#ifndef POINTVEC_HPP
#define POINTVEC_HPP
#include "screen.hpp"
#include <vector>

using std::vector;

class Point{
public:
    vector<double> coordinates;

    Point();
    Point(double x, double y, double z);

    void operator -=(const Point& other);
};

class Vector{
public:
    vector<double> coordinates;

    Vector();
    Vector(double a, double b, double c);

    Vector operator * (const double& n) const;
    Vector operator - (const Vector& other) const;
    Vector operator + (const Vector& other) const;

    double scalar(const Vector& other) const;
    double norm() const;
    Vector unit()const;
    Vector reflect(const Vector& normal) const;
    Vector refract(const Vector& normal, double n, double nPr) const;
};

#endif