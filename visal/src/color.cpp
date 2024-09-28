#include <iostream>

#include "color.hpp"

//operator overloading

std::ostream& operator<<(std::ostream& out, const Color& color){
        out << color.ambient[0] << ", " << color.ambient[1] << ", " <<  color.ambient[2] << endl;
        return out;
}

//Color

Color::Color():ambient(3, 0), diffuse(3, 0), specular(3, 0), reflected(3, 0), refracted(3, 0), shininess(1){}
Color::Color(Json::Value clr):shininess(clr["shininess"].asDouble()){
    for (const auto& amb : clr["ambient"]){
        // cout << amb.asDouble() << endl;
        ambient.push_back(1 - amb.asDouble());  
    }
    for (const auto& dif : clr["diffuse"]){
        diffuse.push_back(dif.asDouble());
    }
    for (const auto& spec : clr["specular"]){
        specular.push_back(spec.asDouble());
    }
    for (const auto&refl : clr["reflected"]){
        reflected.push_back(refl.asDouble());
    }
    for (const auto&refr : clr["refracted"]){
        refracted.push_back(refr.asDouble());
    }
}
Color::Color(const vector<double>& intensity){
    for(double value : intensity){
        if(value < 1 && value > 0){
            ambient.push_back((1 - value)* 255);
        }else{
            ambient.push_back(value * 255);
        }
        diffuse.push_back(value * 255);
        specular.push_back(value * 255);
    }
}


Color Color::calculateAmbient(const Color& ambientLight) const{
    Color result;
    result.ambient.resize(3);
    for(int i = 0; i < 3; ++i){
        result.ambient[i] = ambient[i] * ambientLight.ambient[i];
    }
    return result;
}


Color Color::calculateDiffuse(const Color& lightColor, const Vector& l, const Vector&n) const{
    Color result;
    result.diffuse.resize(3);
    // cout << "original Color diffuse: " << lightColor.diffuse[0] << ", " << lightColor.diffuse[1] << ", " << lightColor.diffuse[2] << endl;

    double l_n = std::max(0.0, n.scalar(l));

    for(int i = 0; i < 3; ++i){
        result.diffuse[i] = diffuse[i] * lightColor.diffuse[i] * l_n;
        // cout << "result.diffuse[" << i << "]: " << result.diffuse[i] << endl;
    }
    return result;
}

Color Color::calculateSpecular(const Color& lightColor, const Vector& r, const Vector& v) const{
    Color result;
    result.specular.resize(3);

    double r_v = std::max(0.0, r.scalar(v));
    double specularFactor = std::pow(r_v, 3 * shininess); //3* shininess is only there to intensify the shininess, can be removed if needed
    for(int i = 0; i < 3; ++i){
        result.specular[i] = specular[i] * lightColor.specular[i] * specularFactor;
    }
    return result;
}

Color Color::calculateReflected(const Color& reflectedLight) const {
    Color result;
    result.reflected.resize(3);

    for (int i = 0; i < 3; ++i) {
        // E_r = K_r * I_r
        result.reflected[i] = reflected[i] * reflectedLight.reflected[i];
    }
    
    return result;
}

Color Color::calculateRefracted(const Color& refractedLight) const {
    Color result;
    result.refracted.resize(3);

    for (int i = 0; i < 3; ++i) {
        // E_t = K_t * I_t
        result.refracted[i] = refracted[i] * refractedLight.refracted[i];
    }
    
    return result;
}