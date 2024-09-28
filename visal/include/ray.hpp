#ifndef RAY_HPP
#define RAY_HPP

#include "pointvec.hpp"
#include "screen.hpp"
#include "nonmem.hpp"

/**
 * @struct Ray
 * @brief A struct representing a ray in 3D space.
 */
struct Ray {
    Point origin; ///< The origin point of the ray.
    Vector direction; ///< The direction vector of the ray.

    /**
     * @brief Default constructor.
     */
    Ray();

    /**
     * @brief Parameterized constructor.
     * @param origin The origin point of the ray.
     * @param direction The direction vector of the ray.
     */
    Ray(const Point& origin, const Vector& direction);

    /**
     * @brief Calculates the point on the ray at a given parameter t.
     * @param t The parameter value.
     * @return The point on the ray at parameter t.
     */
    Point at(double t) const;
};

#endif // RAY_HPP