/**
 * @file object.hpp
 * @brief Defines the Object struct and its derived classes for representing objects in a 3D scene.
 *
 * This header file provides the abstract base class Object, which serves as the foundation for any object in the scene.
 * Derived classes such as Sphere and HalfSpace implement the necessary methods to determine intersections with rays
 * and calculate the color at intersection points. These classes are designed to be used in ray tracing algorithms
 * to render 3D scenes with various lighting effects.
 */

#ifndef OBJECT_HPP
#define OBJECT_HPP

#include "pointvec.hpp"
#include "screen.hpp"
#include "source.hpp"
#include "nonmem.hpp"

/**
 * @struct Object
 * @brief Abstract base class representing an object in the scene.
 *
 * This class serves as the base class for any object in the scene.
 * Derived classes must implement the `intersect` and `getColorAtInter` methods to determine 
 * intersections with rays and calculate color at intersection points, respectively.
 */
struct Object {
    /**
     * @brief Virtual destructor for proper cleanup of derived classes.
     */
    virtual ~Object();

    /**
     * @brief Checks whether a ray intersects the object.
     *
     * This pure virtual function must be implemented by derived classes to determine
     * if a ray, defined by its origin point and direction vector, intersects the object.
     *
     * @param s The starting point of the ray.
     * @param d The direction vector of the ray.
     * @param intersection The point of intersection, if any. This is updated if an intersection is found.
     * @return `true` if the ray intersects the object, `false` otherwise.
     */
    virtual bool intersect(const Point& s, const Vector& d, Point& intersection) const = 0;

    /**
     * @brief Calculates the color at the intersection point.
     *
     * This pure virtual function must be implemented by derived classes to compute
     * the color at the point of intersection, based on the light sources, ambient light, 
     * and view direction.
     *
     * @param intersection The point of intersection on the object.
     * @param viewDir The direction vector from the intersection point to the viewer.
     * @param lightSources The vector containing all light sources in the scene.
     * @param ambientLight The ambient light color affecting the object.
     * @return The computed color at the intersection point.
     */
    virtual Color getColorAtInter(const Point& intersection, const Vector& viewDir, const std::vector<Source>& lightSources, const Color& ambientLight) const = 0;
};

/**
 * @struct Sphere
 * @brief Class representing a spherical object in the scene.
 *
 * The Sphere class defines a sphere by its position, radius, and color. 
 * It can check for intersections with rays and calculate the color at intersection points.
 */
struct Sphere : Object {
    double radius; ///< The radius of the sphere.
    Point position; ///< The position (center) of the sphere in 3D space.
    int index; ///< An optional index for identification of the sphere.
    Color color; ///< The color of the sphere.

    /**
     * @brief Default constructor for the Sphere class.
     *
     * Initializes the sphere with a default radius of 1.0 and default position at the origin.
     */
    Sphere();

    /**
     * @brief Constructor that initializes the sphere using data from a JSON object.
     *
     * The constructor parses the JSON object to set the sphere's position, radius, index, and color.
     *
     * @param sph JSON object containing the sphere's properties.
     */
    Sphere(Json::Value sph);

    /**
     * @brief Determines if a ray intersects with the sphere.
     *
     * This method solves the quadratic equation for intersection of a ray with a sphere.
     *
     * @param s The starting point of the ray.
     * @param d The direction vector of the ray.
     * @param intersection The point of intersection, if any.
     * @return `true` if the ray intersects the sphere, `false` otherwise.
     */
    bool intersect(const Point& s, const Vector& d, Point& intersection) const override;

    /**
     * @brief Computes the color at a specific intersection point on the sphere.
     *
     * This method calculates the final color at the intersection point by combining 
     * ambient, diffuse, and specular lighting based on the scene's light sources.
     *
     * @param intersection The point of intersection on the sphere.
     * @param viewDir The direction vector from the intersection point to the viewer.
     * @param lightSources The vector of light sources in the scene.
     * @param ambientLight The ambient light color.
     * @return The calculated color at the intersection point.
     */
    Color getColorAtInter(const Point& intersection, const Vector& viewDir, const std::vector<Source>& lightSources, const Color& ambientLight) const override;
};

/**
 * @struct HalfSpace
 * @brief Class representing a half-space object in the scene.
 *
 * The HalfSpace class defines a plane that divides the space into two regions.
 * It can check for ray intersections and compute the color at an intersection point.
 */
struct HalfSpace : Object {
    Point position; ///< A point on the plane representing the half-space.
    Vector normal; ///< The normal vector to the plane.
    int index; ///< An optional index for identification of the half-space.
    Color color; ///< The color of the half-space.

    /**
     * @brief Default constructor for the HalfSpace class.
     *
     * Initializes the half-space with a default position and normal vector.
     */
    HalfSpace();

    /**
     * @brief Constructor that initializes the half-space using data from a JSON object.
     *
     * The constructor parses the JSON object to set the half-space's position, normal, index, and color.
     *
     * @param hs JSON object containing the half-space's properties.
     */
    HalfSpace(Json::Value hs);

    /**
     * @brief Determines if a ray intersects with the half-space.
     *
     * This method checks for the intersection of a ray with the plane that defines the half-space.
     *
     * @param s The starting point of the ray.
     * @param d The direction vector of the ray.
     * @param intersection The point of intersection, if any.
     * @return `true` if the ray intersects the half-space, `false` otherwise.
     */
    bool intersect(const Point& s, const Vector& d, Point& intersection) const override;

    /**
     * @brief Computes the color at a specific intersection point on the half-space.
     *
     * This method calculates the final color at the intersection point by combining
     * ambient, diffuse, and specular lighting based on the scene's light sources.
     *
     * @param intersection The point of intersection on the half-space.
     * @param viewDir The direction vector from the intersection point to the viewer.
     * @param lightSources The vector of light sources in the scene.
     * @param ambientLight The ambient light color.
     * @return The calculated color at the intersection point.
     */
    Color getColorAtInter(const Point& intersection, const Vector& viewDir, const std::vector<Source>& lightSources, const Color& ambientLight) const override;
};

#endif
