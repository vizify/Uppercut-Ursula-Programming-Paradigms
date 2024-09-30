#ifndef SOURCE_HPP
#define SOURCE_HPP

#include <vector>
#include <algorithm>
#include <jsoncpp/json/json.h>
//#include <json/json.h> //for MacOS

#include "pointvec.hpp"
#include "screen.hpp"
#include "color.hpp"

using std::vector;

/**
 * @struct Source
 * @brief A struct representing a light source in the scene.
 */
struct Source {
    Point position; ///< The position of the light source.
    vector<double> intensity; ///< The intensity of the light source.

    /**
     * @brief Default constructor.
     */
    Source();

    /**
     * @brief Parameterized constructor.
     * @param src JSON value to initialize the light source.
     */
    Source(Json::Value src);
};

/**
 * @struct Medium
 * @brief A struct representing the medium properties in the scene.
 */
struct Medium {
    Color ambient; ///< The ambient color of the medium.
    int index; ///< The refractive index of the medium.
    int recursion; ///< The recursion depth for ray tracing.

    /**
     * @brief Default constructor.
     */
    Medium();

    /**
     * @brief Parameterized constructor.
     * @param root JSON value to initialize the medium.
     */
    Medium(Json::Value root);
};

#endif // SOURCE_HPP