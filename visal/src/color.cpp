#include "color.hpp"

//Color

Color::Color():ambient(3, 0), diffuse(3, 0), specular(3, 0), reflected(3, 0), refracted(3, 0), shininess(1){}
Color::Color(Json::Value clr):shininess(clr["shininess"].asInt()){
    for (const auto& amb : clr["ambient"]){
        ambient.push_back(amb.asDouble());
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

    // Debug print statements
    // std::cout << "Parsed Color:" << std::endl;
    // std::cout << "Ambient: ";
    // for (const auto& val : ambient) {
    //     std::cout << val << " ";
    // }
    // std::cout << std::endl;

    // std::cout << "Diffuse: ";
    // for (const auto& val : diffuse) {
    //     std::cout << val << " ";
    // }
    // std::cout << std::endl;

    // std::cout << "Specular: ";
    // for (const auto& val : specular) {
    //     std::cout << val << " ";
    // }
    // std::cout << std::endl;

    // std::cout << "Reflected: ";
    // for (const auto& val : reflected) {
    //     std::cout << val << " ";
    // }
    // std::cout << std::endl;

    // std::cout << "Refracted: ";
    // for (const auto& val : refracted) {
    //     std::cout << val << " ";
    // }
    // std::cout << std::endl;

    // std::cout << "Shininess: " << shininess << std::endl;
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
    result.ambient.resize(3);

    // Debug print statements
    // std::cout << "Current ambient: ";
    // for (const auto& val : ambient) {
    //     std::cout << val << " ";
    // }
    // std::cout << std::endl;

    // std::cout << "Ambient light: ";
    // for (const auto& val : ambientLight.ambient) {
    //     std::cout << val << " ";
    // }
    // std::cout << std::endl;

    for(int i = 0; i < 3; ++i){
        result.ambient[i] = ambient[i] * ambientLight.ambient[i];
    }
    return result;
}


Color Color::calculateDiffuse(const Color& lightColor, const Vector& l, const Vector&n) const{
    Color result;
    result.diffuse.resize(3);
    // cout << "original Color diffuse: " << lightColor.diffuse[0] << ", " << lightColor.diffuse[1] << ", " << lightColor.diffuse[2] << endl;

    double l_n = std::max(0.0, l.scalar(n));
    // cout << "l_n: " << l_n << endl;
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
    double specularFactor = std::pow(r_v, shininess);
    for(int i = 0; i < 3; ++i){
        result.specular[i] = specular[i] * lightColor.specular[i] * specularFactor;
    }
    return result;
}