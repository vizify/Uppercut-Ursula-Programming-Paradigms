#ifndef COLOR_HPP
#define COLOR_HPP

#include <vector>
#include <jsoncpp/json/json.h>
#include <iostream>
//#include <json/json.h> //for MacOS

#include "pointvec.hpp"

using std::vector;

/**
 * @struct Color
 * @brief A struct representing the color properties of an object.
 */
struct Color{
    vector<double> ambient; ///< Ambient color component.
    vector<double> diffuse; ///< Diffuse color component.
    vector<double> specular; ///< Specular color component.
    vector<double> reflected; ///< Reflected color component.
    vector<double> refracted; ///< Refracted color component.
    double shininess; ///< Shininess factor for specular highlights.

    /**
     * @brief Overloads the output stream operator for the Color struct.
     * @param out The output stream.
     * @param color The color to output.
     * @return The output stream.
     */
    friend std::ostream& operator<<(std::ostream& out, const Color& color);

    /**
     * @brief Default constructor.
     */
    Color();

    /**
     * @brief Parameterized constructor.
     * @param clr JSON value to initialize the color.
     */
    Color(Json::Value clr);

    /**
     * @brief Parameterized constructor.
     * @param intensity The intensity values for the color components.
     */
    Color(const vector<double>& intensity);
    
    /**
     * @brief Calculates the ambient color component.
     * @param ambientLight The ambient light color.
     * @return The resulting ambient color.
     */
    Color calculateAmbient(const Color& ambientLight) const;

    /**
     * @brief Calculates the diffuse color component.
     * @param lightColor The color of the light source.
     * @param l The direction vector from the light source.
     * @param n The normal vector at the intersection point.
     * @return The resulting diffuse color.
     */
    Color calculateDiffuse(const Color& lightColor, const Vector& l, const Vector& n) const;
    
    /**
     * @brief Calculates the specular color component.
     * @param lightColor The color of the light source.
     * @param r The reflection direction vector.
     * @param v The view direction vector.
     * @return The resulting specular color.
     */
    Color calculateSpecular(const Color& lightColor, const Vector& r, const Vector& v) const;
    
    /**
     * @brief Calculates the reflected color component.
     * @param reflectedLight The reflected light color.
     * @return The resulting reflected color.
     */
    Color calculateReflected(const Color& reflectedLight) const;
    
    /**
     * @brief Calculates the refracted color component.
     * @param refractedLight The refracted light color.
     * @return The resulting refracted color.
     */
    Color calculateRefracted(const Color& refractedLight) const;
};

#endif