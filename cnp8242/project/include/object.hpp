#ifndef OBJECT_HPP
#define OBJECT_HPP
#include "screen.hpp"
#include "pointvec.hpp"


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
    Color getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const;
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