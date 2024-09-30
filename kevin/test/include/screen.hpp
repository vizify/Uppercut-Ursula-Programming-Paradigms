#ifndef HEADER_HPP
#define HEADER_HPP

#include <vector>
#include <jsoncpp/json/json.h>
//#include <json/json.h> //for MacOS
#include <cmath>
#include <ostream>

#include "pointvec.hpp"
#include "source.hpp"
#include "color.hpp"

using std::vector;

/**
 * @struct Screen
 * @brief Forward declaration of the Screen struct.
 */
struct Screen;

/**
 * @struct Pixel
 * @brief A struct representing a pixel on the screen.
 */
struct Pixel {
    Point position; ///< The position of the pixel.
    Color color; ///< The color of the pixel.

    /**
     * @brief Default constructor.
     */
    Pixel();

    /**
     * @brief Parameterized constructor.
     * @param scr The screen to which the pixel belongs.
     * @param col The color of the pixel.
     * @param dpi The dots per inch (DPI) of the screen.
     */
    Pixel(Screen scr, Color col = Color(), int dpi = 1);
};

/**
 * @struct Screen
 * @brief A struct representing a screen.
 */
struct Screen {
    int dpi; ///< The dots per inch (DPI) of the screen.
    vector<int> dimensions; ///< The dimensions of the screen.
    Point position; ///< The position of the screen.
    Point observer; ///< The observer's position.
    vector<vector<Pixel>> pixels; ///< 2D vector of pixels (representing a 2D screen).

    /**
     * @brief Default constructor.
     */
    Screen();

    /**
     * @brief Parameterized constructor.
     * @param root JSON value to initialize the screen.
     */
    Screen(Json::Value root);

    /**
     * @brief Initializes the pixels on the screen.
     */
    void initPix();

    /**
     * @brief Sets the color of a pixel at a specific position.
     * @param x The x-coordinate of the pixel.
     * @param y The y-coordinate of the pixel.
     * @param color The color to set.
     */
    void setPixCol(int x, int y, const Color& color);

    /**
     * @brief Gets the color of a pixel at a specific position.
     * @param x The x-coordinate of the pixel.
     * @param y The y-coordinate of the pixel.
     * @return The color of the pixel.
     */
    Color getPixCol(int x, int y) const;
};

#endif // HEADER_HPP