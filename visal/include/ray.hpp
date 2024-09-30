#ifndef RAY_HPP
#define RAY_HPP

#include "pointvec.hpp"
#include "screen.hpp"
#include "nonmem.hpp"

/**
 * @struct Ray
 * @brief A struct representing a ray in 3D space.
 *
 * A ray is defined by an origin point and a direction vector. Rays are commonly
 * used in ray tracing algorithms to determine intersections with objects in 3D space.
 */
struct Ray {
    /**
     * @brief The origin point of the ray.
     */
    Point origin;

    /**
     * @brief The direction vector of the ray.
     *
     * The direction is typically normalized (unit vector) to simplify calculations.
     */
    Vector direction;

    /**
     * @brief Default constructor.
     *
     * Initializes the ray with the origin at (0, 0, 0) and a default direction vector.
     */
    Ray();

    /**
     * @brief Parameterized constructor.
     *
     * Constructs a ray with the given origin and direction. The direction vector
     * is normalized internally to ensure it is a unit vector.
     *
     * @param origin The origin point of the ray.
     * @param direction The direction vector of the ray (will be normalized).
     */
    Ray(const Point& origin, const Vector& direction);

    /**
     * @brief Overloads the output stream operator for the Ray struct.
     *
     * This allows for printing the ray's origin and direction to an output stream.
     *
     * @param out The output stream.
     * @param ray The ray to output.
     * @return The output stream with the ray's data.
     */
    friend std::ostream& operator<< (std::ostream& out, const Ray& ray);
};

#endif // RAY_HPP
