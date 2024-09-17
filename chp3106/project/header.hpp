#ifndef HEADER_HPP
#define HEADER_HPP

#include <iostream>
#include <fstream>
#include <vector>
#include <jsoncpp/json/json.h>
#include <cmath>

using std::vector;

class Screen{
public:
    int dpi;
    vector<int> dimensions;
    Point position;
    Point observer;

    Screen();
    Screen(Json::Value root);
};

class Medium{
public:
    vector<double> ambient;
    int index;
    int recursion;

    Medium();
    Medium(Json::Value root);
};

class Source{
public:
    Point position;
    vector<int> intensity;

    Source();
    Source(Json::Value src);
};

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

class Color{
public:
    vector<int> ambient;
    vector<int> diffuse;
    vector<int> specular;
    vector<int> reflected;
    vector<int> refracted;
    int shininess;

    Color();
    Color(Json::Value clr);
    
    Color calculateAmbient(const Color& ambientLight) const;
    Color calculateDiffuse(const Color& lightColor, const Vector& l, const Vector& n) const;
    Color calculateSpecular(const Color& lightColor, const Vector& r, const Vector& v) const;
};

class Object{
public:
    virtual bool intersect(const Point& s, const Vector& d, Point& intersection) const = 0;
    // Union unionObj;
    // Intersection intersectionObj;
    // Difference differenceObj;

    // Object();
    // Object(Json::Value root);
};

class Sphere : public Object{
public:
    Point position;
    double radius;
    Color color;
    int index;

    Sphere();
    Sphere(Json::Value sph);
    bool intersect(const Point& s, const Vector& d, Point& intersection) const override;
};

class Scaling{
public:
    vector<int> factors;
    Sphere subject;

    Scaling();
    Scaling(Json::Value scl);
};

class HalfSpace : public Object{
public:
    Point position;
    Vector normal;
    Color color;
    int index;

    HalfSpace();
    HalfSpace(Json::Value hs);
    bool intersect(const Point& s, const Vector& d, Point& intersection) const override;
};

class Translation{
public:
    vector<double> factors;
    HalfSpace subject;

    Translation();
    Translation(Json::Value trnsl);
};

class Rotation{
public:
    double angle;
    Vector direction;
    Sphere subject;

    Rotation();
    Rotation(Json::Value rot);
};

class Union{
public:
    Scaling scaling;
    Translation translation;

    Union();
    Union(Json::Value un);
};

class Intersection{
public:
    Scaling scaling;
    Translation translation;

    Intersection();
    Intersection(Json::Value intrs);
};

class Difference{
public:
    Scaling scaling;
    Translation translation;

    Difference();
    Difference(Json::Value diff);
};


#endif