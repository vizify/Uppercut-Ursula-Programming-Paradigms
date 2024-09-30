/**
 * @file source.hpp
 * @brief Defines the Source struct and its associated methods for representing light sources in a 3D scene.
 *
 * This header file provides the Source struct, which encapsulates the properties and operations
 * for point light sources in a 3D scene. A light source is defined by its position in 3D space
 * and its intensity, represented as RGB components. The Source struct includes constructors for
 * initialization from default values or from a JSON object, making it suitable for use in ray tracing
 * algorithms and other 3D rendering techniques.
 */

#ifndef SOURCE_HPP
#define SOURCE_HPP

#include <vector>
#include <algorithm>
#include <jsoncpp/json/json.h>
//#include <json/json.h> // for MacOS

#include "pointvec.hpp"
#include "screen.hpp"
#include "color.hpp"

using std::vector;

/**
 * @struct Source
 * @brief A struct representing a light source in the scene.
 *
 * The `Source` struct models a point light source, with a position in 3D space and an intensity. 
 * The intensity represents the strength of the light in RGB components.
 */
struct Source {
    /**
     * @brief The position of the light source in 3D space.
     */
    Point position;

    /**
     * @brief The intensity of the light source.
     *
     * A vector containing the RGB components of the light source's intensity.
     */
    vector<double> intensity;

    /**
     * @brief Default constructor.
     *
     * Initializes the light source with the position at the origin and an intensity of zero for all RGB components.
     */
    Source();

    /**
     * @brief Parameterized constructor.
     *
     * Initializes the light source from a JSON object, extracting the position and intensity values.
     *
     * @param src The JSON object containing the light source's properties.
     */
    Source(Json::Value src);
};

#endif // SOURCE_HPP
