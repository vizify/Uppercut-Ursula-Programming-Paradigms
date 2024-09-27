#ifndef COLOR_HPP
#define COLOR_HPP

#include <vector>
#include <jsoncpp/json/json.h>
#include <iostream>
//#include <json/json.h> //for MacOS

#include "pointvec.hpp"

using std::vector;

struct Color{
    vector<double> ambient;
    vector<double> diffuse;
    vector<double> specular;
    vector<double> reflected;
    vector<double> refracted;
    double shininess;

    friend std::ostream& operator<<(std::ostream& out, const Color& color);

    Color();
    Color(Json::Value clr);
    Color(const vector<double>& intensity);
    
    Color calculateAmbient(const Color& ambientLight) const;
    Color calculateDiffuse(const Color& lightColor, const Vector& l, const Vector& n) const;
    Color calculateSpecular(const Color& lightColor, const Vector& r, const Vector& v) const;
    Color calculateReflected(const Color& reflectedLight) const;
    Color calculateRefracted(const Color& refractedLight) const;
};

#endif