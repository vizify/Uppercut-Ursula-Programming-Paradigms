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
     * @brief Overloads the output stream operator for the Ray struct.
     * @param out The output stream.
     * @param ray The ray to output.
     * @return The output stream.
     */
    friend std::ostream& operator<< (std::ostream& out, const Ray& ray);
};

#endif // RAY_HPP