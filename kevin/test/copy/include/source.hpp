#ifndef SOURCE_HPP
#define SOURCE_HPP

#include <vector>
#include "screen.hpp"

using std::vector;


struct Source{
    Point position;
    vector<double> intensity;

    Source();
    Source(Json::Value src);
};


struct Color{
    vector<double> ambient;
    vector<int> diffuse;
    vector<int> specular;
    vector<int> reflected;
    vector<int> refracted;
    int shininess;

    Color();
    Color(Json::Value clr);
    Color(const vector<double>& intensity);
    
    Color calculateAmbient(const Color& ambientLight) const;
    Color calculateDiffuse(const Color& lightColor, const Vector& l, const Vector& n) const;
    Color calculateSpecular(const Color& lightColor, const Vector& r, const Vector& v) const;
};

struct Medium{
    Color ambient;
    int index;
    int recursion;

    Medium();
    Medium(Json::Value root);
};

#endif