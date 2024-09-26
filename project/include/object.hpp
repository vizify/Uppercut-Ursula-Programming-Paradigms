#ifndef OBJECT_HPP
#define OBJECT_HPP

#include "pointvec.hpp"
#include "screen.hpp"
#include "source.hpp"
#include "nonmem.hpp"


struct Object{
public:
    
    virtual ~Object();
    virtual bool intersect(const Point& s, const Vector& d, Point& intersection) const = 0;
    virtual Color getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const = 0;

    // Union unionObj;
    // Intersection intersectionObj;
    // Difference differenceObj;

    // Object();
    // Object(Json::Value root);
};

struct Sphere : Object{
    double radius;
    Point position;
    int index;
    Color color;

    Sphere();
    Sphere(Json::Value sph);
    bool intersect(const Point& s, const Vector& d, Point& intersection) const override;
    Color getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const override;
};

struct Scaling{
public:
    vector<int> factors;
    Sphere subject;

    Scaling();
    Scaling(Json::Value scl);
};

struct HalfSpace : Object{
    Point position;
    Vector normal;
    int index;
    Color color;

    HalfSpace();
    HalfSpace(Json::Value hs);
    bool intersect(const Point& s, const Vector& d, Point& intersection) const override;
    Color getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const override;
};

struct Translation{
    vector<double> factors;
    HalfSpace subject;

    Translation();
    Translation(Json::Value trnsl);
};

struct Rotation{
    double angle;
    Vector direction;
    Sphere subject;

    Rotation();
    Rotation(Json::Value rot);
};

struct Union{
    Scaling scaling;
    Translation translation;

    Union();
    Union(Json::Value un);
};

struct Intersection{
    Scaling scaling;
    Translation translation;

    Intersection();
    Intersection(Json::Value intrs);
};

struct Difference{
    Scaling scaling;
    Translation translation;

    Difference();
    Difference(Json::Value diff);
};


#endif