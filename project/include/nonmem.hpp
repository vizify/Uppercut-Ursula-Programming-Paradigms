/**
 * @file nonmem.hpp
 * @brief Defines non-member functions for various operations in the ray tracing project.
 *
 * This header file provides a collection of non-member functions that perform essential operations
 * such as vector calculations, ray tracing, shadow checking, color blending, and object transformations.
 * These functions are designed to be used in conjunction with the ray tracing algorithms and shading models
 * to render 3D scenes with various lighting effects.
 */

#ifndef NONMEM_HPP
#define NONMEM_HPP

#include <vector>
#include "pointvec.hpp"
#include "screen.hpp"
#include "object.hpp"
#include "source.hpp"
#include "ray.hpp"

using std::vector;

/**
 * @struct Screen
 * @brief Forward declaration of the Screen struct.
 */
struct Screen;

/**
 * @struct Object
 * @brief Forward declaration of the Object struct.
 */
struct Object;

/**
 * @struct Ray
 * @brief Forward declaration of the Ray struct.
 */
struct Ray;

/**
 * @brief Computes the vector from point a to point b.
 *
 * This function calculates the vector from the starting point `a` to the ending point `b`.
 *
 * @param a The starting point.
 * @param b The ending point.
 * @return The vector from point a to point b.
 */
Vector getVec(const Point& a, const Point& b);

/**
 * @brief Computes the view direction vector from the intersection point to the ray origin.
 *
 * This function calculates the direction of the viewer's line of sight from the
 * intersection point of a ray to the viewer's position (ray origin).
 *
 * @param intersection The intersection point.
 * @param rayOrigin The origin of the ray (the viewer's position).
 * @return The normalized view direction vector.
 */
Vector getViewDirection(const Point& intersection, const Point& rayOrigin);

/**
 * @brief Computes the direction vector of a ray from the observer to the screen position.
 *
 * This function calculates the direction of a ray originating from the observer's position 
 * and passing through a specific point on the screen.
 *
 * @param observer The observer's position.
 * @param screenPosition The position on the screen.
 * @return The normalized direction vector of the ray.
 */
Vector getRayDir(const Point& observer, const Point& screenPosition);

/**
 * @brief Traces a ray through the scene and computes the color at the intersection point.
 *
 * This function traces a ray in the scene, checks for intersections with objects,
 * and computes the resulting color based on lighting conditions.
 *
 * @param ray The ray to trace.
 * @param objects The objects in the scene.
 * @param lightSources The light sources in the scene.
 * @param ambientLight The ambient light colors in the scene.
 * @return The color at the ray's intersection point with an object.
 */
Color traceRay(Ray ray, const vector<Object*>& objects, const vector<Source>& lightSources, const vector<Color>& ambientLight);

/**
 * @brief Checks if a point is in shadow with respect to a light source.
 *
 * This function casts a shadow ray from the intersection point towards the light source.
 * It checks if any objects block the light from reaching the intersection point, 
 * indicating that the point is in shadow.
 *
 * @param intersection The intersection point.
 * @param light The light source.
 * @param objects The objects in the scene.
 * @param hitObject The object that was hit by the ray.
 * @return True if the intersection point is in shadow, false otherwise.
 */
bool isInShadow(const Point& intersection, const Source& light, const vector<Object*>& objects, const Object* hitObject);

/**
 * @brief Combines two color components using a specific formula.
 *
 * This function combines two color components using the formula `1 - (1 - one) * (1 - two)`,
 * which is typically used for blending color channels.
 *
 * @param one The first color component.
 * @param two The second color component.
 * @return The combined color component.
 */
double colorComb(const double& one, const double& two);

/**
 * @brief Handles transformations such as scaling, translation, and rotation.
 *
 * This function checks if the given JSON value contains a transformation
 * (scaling, translation, or rotation) and recursively parses the subject
 * of the transformation to apply the appropriate changes.
 *
 * @param transform The JSON value containing the transformation.
 * @return A pointer to the parsed Object, or nullptr if no valid transformation is found.
 */
Object* handleTransformation(const Json::Value& transform);

/**
 * @brief Parses a JSON value to create an Object.
 *
 * This function checks if the given JSON value contains a specific object type
 * (e.g., sphere or half-space) and creates the corresponding object. If the JSON value
 * contains a transformation, it delegates the parsing to `handleTransformation`.
 *
 * @param obj The JSON value containing the object data.
 * @return A pointer to the created Object, or nullptr if no valid object is found.
 */
Object* parseObject(const Json::Value& obj);

#endif // NONMEM_HPP
