#include "source.hpp"

//Vector

Vector::Vector(): coordinates(4, 0){}
Vector::Vector(double a, double b, double c): coordinates{a, b, c, 0}{}

//Color

Color::Color():ambient(3, 0), diffuse(3, 0), specular(3, 0), reflected(3, 0), refracted(3, 0), shininess(1){}
Color::Color(Json::Value clr):shininess(clr["shininess"].asInt()){
    for (const auto& amb : clr["ambient"]){
        ambient.push_back(amb.asInt());
    }
    for (const auto& dif : clr["diffuse"]){
        diffuse.push_back(dif.asInt());
    }
    for (const auto& spec : clr["specular"]){
        specular.push_back(spec.asInt());
    }
    for (const auto&refl : clr["reflected"]){
        reflected.push_back(refl.asInt());
    }
    for (const auto&refr : clr["refracted"]){
        refracted.push_back(refr.asInt());
    }
}
Color::Color(const vector<double>& intensity){
    for(double value : intensity){
        ambient.push_back(static_cast<int>(value * 255));
        diffuse.push_back(static_cast<int>(value * 255));
        specular.push_back(static_cast<int>(value * 255));
    }
}

Color Color::calculateAmbient(const Color& ambientLight) const{
    Color result;
    for(int i = 0; i < 3; ++i){
        result.ambient.push_back(ambient[i] * ambientLight.ambient[i]);
    }
    return result;
}

Color Color::calculateDiffuse(const Color& lightColor, const Vector& l, const Vector&n) const{
    Color result;
    double l_n = std::max(0.0, l.scalar(n));
    for(int i = 0; i < 3; ++i){
        result.diffuse.push_back(diffuse[i] * lightColor.diffuse[i] * l_n);
    }
    return result;
}

Color Color::calculateSpecular(const Color& lightColor, const Vector& r, const Vector& v) const{
    Color result;
    double r_v = std::max(0.0, r.scalar(v));
    double specularFactor = std::pow(r_v, shininess);
    for(int i = 0; i < 3; ++i){
        result.specular.push_back(specular[i] * lightColor.specular[i] * specularFactor);
    }
    return result;
}