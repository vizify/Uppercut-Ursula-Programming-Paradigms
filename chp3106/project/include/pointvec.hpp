#ifndef POINTVEC_HPP
#define POINTVEC_HPP
#include "screen.hpp"
#include <vector>
#include <fstream>
#include <iostream>

using std::vector, std::cout, std::endl;

class Point{
public:
    vector<double> coordinates;

    Point();
    Point(double x, double y, double z);

    friend std::ostream& operator <<(std::ostream& out, const Point& vec){
        out << "[" << vec.coordinates[0] << ", " << vec.coordinates[1] << ", " << vec.coordinates[2] << "]";
        return out;
    }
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
    friend std::ostream& operator <<(std::ostream& out, const Vector& vec){
        out << "[" << vec.coordinates[0] << ", " << vec.coordinates[1] << ", " << vec.coordinates[2] << "]";
        return out;
    }

    double scalar(const Vector& other) const;
    double norm() const;
    Vector unit()const;
    Vector reflect(const Vector& normal) const;
    Vector refract(const Vector& normal, double n, double nPr) const;
};

#endif