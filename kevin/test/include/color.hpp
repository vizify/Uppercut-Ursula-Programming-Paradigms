/**
 * @file color.hpp
 * @brief Defines the Color struct and its associated methods for managing the color properties of objects in a scene.
 *
 * This header file provides the Color struct, which encapsulates the color properties and coefficients 
 * for rendering different lighting effects, such as ambient, diffuse, specular, reflected, and refracted colors. 
 * It includes various methods for calculating color components based on light interactions.
 * The Color struct is designed to be used in conjunction with ray tracing algorithms and shading models.
 */

#ifndef COLOR_HPP
#define COLOR_HPP

#include <vector>
#include <jsoncpp/json/json.h>
#include <iostream>
//#include <json/json.h> // Uncomment for MacOS compatibility

#include "pointvec.hpp"

using std::vector;

/**
 * @struct Color
 * @brief Represents the color properties and coefficients of an object for different lighting effects.
 *
 * The Color struct encapsulates different color components such as ambient, diffuse, specular, reflected, 
 * and refracted colors. It also includes a shininess factor used for specular highlights. The struct provides 
 * methods to calculate these color components based on interactions with light sources, reflection, and refraction.
 */
struct Color{
    vector<double> ambient; ///< Ambient color component [R, G, B] (values range from 0 to 255).
    vector<double> diffuse; ///< Diffuse color component [R, G, B] (values range from 0 to 255).
    vector<double> specular; ///< Specular color component [R, G, B] (values range from 0 to 255).
    vector<double> reflected; ///< Reflected color component [R, G, B] (values range from 0 to 255).
    vector<double> refracted; ///< Refracted color component [R, G, B] (values range from 0 to 255).
    double shininess; ///< Shininess factor for calculating specular highlights (higher value results in a smaller, sharper highlight).

    /**
     * @brief Overloads the output stream operator to print the Color struct.
     * 
     * This method enables the Color struct to be printed to an output stream (e.g., std::cout) for debugging purposes.
     *
     * @param out The output stream (e.g., std::cout).
     * @param color The Color struct to output.
     * @return The modified output stream.
     */
    friend std::ostream& operator<<(std::ostream& out, const Color& color);

    /**
     * @brief Default constructor that initializes color components to zero.
     *
     * Initializes all color components (ambient, diffuse, specular, reflected, and refracted) to zero
     * and sets the shininess factor to a default value of 1.
     */
    Color();

    /**
     * @brief Constructs a Color object from a JSON value.
     *
     * Initializes the color components and shininess factor using values from the provided JSON object.
     * The JSON object should contain fields for "ambient", "diffuse", "specular", "reflected", "refracted", and "shininess".
     *
     * @param clr A JSON object containing color properties.
     */
    Color(Json::Value clr);

    /**
     * @brief Constructs a Color object from a vector of intensity values.
     *
     * Initializes the color components (ambient, diffuse, and specular) based on the provided intensity values.
     * Each value in the intensity vector should range between 0 and 1.
     *
     * @param intensity A vector of intensity values for the color components.
     */
    Color(const vector<double>& intensity);

    /**
     * @brief Calculates the ambient color component based on the given ambient light.
     *
     * The resulting color is computed as the product of the object's ambient color component and 
     * the ambient light color.
     *
     * @param ambientLight The ambient light color.
     * @return The resulting ambient color component.
     */
    Color calculateAmbient(const Color& ambientLight) const;

    /**
     * @brief Calculates the diffuse color component based on the given light source and normal vector.
     *
     * The diffuse component is computed using Lambert's cosine law: \f$ I_d = K_d \cdot L \cdot (L \cdot N) \f$,
     * where \f$ L \f$ is the light direction, \f$ N \f$ is the normal at the intersection point, and \f$ K_d \f$
     * is the object's diffuse coefficient.
     *
     * @param lightColor The color of the light source.
     * @param l The direction vector from the light source.
     * @param n The normal vector at the intersection point.
     * @return The resulting diffuse color component.
     */
    Color calculateDiffuse(const Color& lightColor, const Vector& l, const Vector& n) const;

    /**
     * @brief Calculates the specular color component based on the given light source, reflection, and view direction.
     *
     * The specular component is computed using the Phong reflection model: \f$ I_s = K_s \cdot L \cdot (R \cdot V)^{\text{shininess}} \f$,
     * where \f$ R \f$ is the reflection direction, \f$ V \f$ is the view direction, and \f$ K_s \f$ is the object's specular coefficient.
     *
     * @param lightColor The color of the light source.
     * @param r The reflection direction vector.
     * @param v The view direction vector.
     * @return The resulting specular color component.
     */
    Color calculateSpecular(const Color& lightColor, const Vector& r, const Vector& v) const;

    /**
     * @brief Calculates the reflected color component based on the given reflected light.
     *
     * The reflected component is computed as: \f$ E_r = K_r \cdot I_r \f$, where \f$ K_r \f$ is the object's reflection coefficient
     * and \f$ I_r \f$ is the reflected light color.
     *
     * @param reflectedLight The reflected light color.
     * @return The resulting reflected color component.
     */
    Color calculateReflected(const Color& reflectedLight) const;

    /**
     * @brief Calculates the refracted color component based on the given refracted light.
     *
     * The refracted component is computed as: \f$ E_t = K_t \cdot I_t \f$, where \f$ K_t \f$ is the object's refraction coefficient
     * and \f$ I_t \f$ is the refracted light color.
     *
     * @param refractedLight The refracted light color.
     * @return The resulting refracted color component.
     */
    Color calculateRefracted(const Color& refractedLight) const;
};

#endif // COLOR_HPP
