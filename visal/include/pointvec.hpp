#ifndef POINTVEC_HPP
#define POINTVEC_HPP

#include <vector>
#include <iostream>
#include <cmath>

using std::vector, std::cout, std::endl;

struct Vector;

struct Point{
    vector<double> coordinates;

    Point();
    Point(double x, double y, double z);

    friend std::ostream& operator <<(std::ostream& out, const Point& vec);
    void operator-= (const Point& other);
    void operator+= (const Point& other);
    Point operator+ (const Point& other) const;
    Point operator - (const Point& other) const;
    Point operator+ (const Vector& other) const;

    double scalar(const Point& other) const;
    double norm() const;

};

struct Vector{
    vector<double> coordinates;

    Vector();
    Vector(double a, double b, double c);

    Vector operator * (const double& n) const;
    Vector operator - (const Vector& other) const;
    Vector operator + (const Vector& other) const;
    friend std::ostream& operator <<(std::ostream& out, const Vector& vec);
    
    double scalar(const Vector& other) const;
    double norm() const;
    Vector unit()const;
    Vector reflect(const Vector& normal) const;
    Vector refract(const Vector& normal, double n, double nPr) const;
    Vector reverse()const ;
};

#endif