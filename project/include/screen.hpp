/**
 * @file screen.hpp
 * @brief Defines the Screen and Pixel structs and their associated methods for managing a 2D screen in 3D space.
 *
 * This header file provides the Screen and Pixel structs, which encapsulate the properties and operations
 * for a 2D screen composed of pixels in a 3D space. The Screen struct models a screen with dimensions, position,
 * observer, and DPI, while the Pixel struct models individual pixels with positions and colors. These structs
 * include methods for initializing pixels, setting and getting pixel colors, and are designed to be used in
 * conjunction with ray tracing algorithms and other 3D rendering techniques.
 */

#ifndef SCREEN_HPP
#define SCREEN_HPP

#include <vector>
#include <jsoncpp/json/json.h>
//#include <json/json.h> // for MacOS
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
 *
 * This struct models a pixel on a 2D screen. Each pixel has a position in 3D space
 * and a color associated with it.
 */
struct Pixel {
    /**
     * @brief The position of the pixel in 3D space.
     */
    Point position;

    /**
     * @brief The color of the pixel.
     */
    Color color;

    /**
     * @brief Default constructor.
     *
     * Initializes the pixel with a default position at (0, 0, 0) and a default color.
     */
    Pixel();

    /**
     * @brief Parameterized constructor.
     *
     * Initializes the pixel with a specific screen, color, and DPI.
     * 
     * @param scr The screen to which the pixel belongs.
     * @param col The color of the pixel.
     * @param dpi The dots per inch (DPI) of the screen.
     */
    Pixel(Screen scr, Color col = Color(), int dpi = 1);
};

/**
 * @struct Screen
 * @brief A struct representing a 2D screen in 3D space.
 *
 * This struct models a screen that consists of a grid of pixels, defined by its dimensions, position, observer, and DPI.
 */
struct Screen {
    /**
     * @brief The dots per inch (DPI) of the screen.
     */
    int dpi;

    /**
     * @brief The dimensions of the screen (width and height in pixels).
     */
    vector<int> dimensions;

    /**
     * @brief The position of the screen in 3D space.
     */
    Point position;

    /**
     * @brief The position of the observer (camera) in 3D space.
     */
    Point observer;

    /**
     * @brief A 2D vector representing the pixels on the screen.
     */
    vector<vector<Pixel>> pixels;

    /**
     * @brief Default constructor.
     *
     * Initializes the screen with a DPI of 60, default dimensions, and default position and observer points.
     */
    Screen();

    /**
     * @brief Parameterized constructor.
     *
     * Initializes the screen from a JSON object, extracting details like DPI, dimensions, observer, and position.
     * 
     * @param root The JSON object containing screen properties.
     */
    Screen(Json::Value root);

    /**
     * @brief Initializes the pixels on the screen.
     *
     * This method sets up the pixel grid based on the screen's dimensions and DPI, positioning the pixels accordingly.
     */
    void initPix();

    /**
     * @brief Sets the color of a pixel at a specific position.
     *
     * Updates the color of the pixel at the given (x, y) coordinates on the screen.
     * 
     * @param x The x-coordinate of the pixel.
     * @param y The y-coordinate of the pixel.
     * @param color The color to set.
     */
    void setPixCol(int x, int y, const Color& color);

    /**
     * @brief Gets the color of a pixel at a specific position.
     *
     * Retrieves the color of the pixel at the given (x, y) coordinates on the screen.
     * 
     * @param x The x-coordinate of the pixel.
     * @param y The y-coordinate of the pixel.
     * @return The color of the pixel, or a default color if the coordinates are out of bounds.
     */
    Color getPixCol(int x, int y) const;
};

#endif // SCREEN_HPP
