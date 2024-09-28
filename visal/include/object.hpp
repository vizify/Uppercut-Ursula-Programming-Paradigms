#ifndef OBJECT_HPP
#define OBJECT_HPP

#include "pointvec.hpp"
#include "screen.hpp"
#include "source.hpp"
#include "nonmem.hpp"

/**
 * @struct Object
 * @brief Abstract base class for all objects in the scene.
 */
struct Object{
    /**
     * @brief Virtual destructor.
     */
    virtual ~Object();

        /**
     * @brief Pure virtual function to check for intersection with a ray.
     * @param s The starting point of the ray.
     * @param d The direction vector of the ray.
     * @param intersection The point of intersection (if any).
     * @return True if the ray intersects the object, false otherwise.
     */
    virtual bool intersect(const Point& s, const Vector& d, Point& intersection) const = 0;

        /**
     * @brief Pure virtual function to get the color at the intersection point.
     * @param intersection The point of intersection.
     * @param viewDir The direction vector from the intersection point to the viewer.
     * @param lightSources The light sources in the scene.
     * @param ambientLight The ambient light color.
     * @return The color at the intersection point.
     */
    virtual Color getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const = 0;
};

/**
 * @struct Sphere
 * @brief A class representing a sphere object.
 */
struct Sphere : Object{
    double radius; ///< The radius of the sphere.
    Point position; ///< The position of the sphere.
    int index; ///< The index of the sphere.
    Color color; ///< The color of the sphere.

    /**
     * @brief Default constructor.
     */
    Sphere();

    /**
     * @brief Parameterized constructor.
     * @param sph JSON value to initialize the sphere.
     */
    Sphere(Json::Value sph);

    /**
     * @brief Checks for intersection with a ray.
     * @param s The starting point of the ray.
     * @param d The direction vector of the ray.
     * @param intersection The point of intersection (if any).
     * @return True if the ray intersects the sphere, false otherwise.
     */
    bool intersect(const Point& s, const Vector& d, Point& intersection) const override;
    
    /**
     * @brief Gets the color at the intersection point.
     * @param intersection The point of intersection.
     * @param viewDir The direction vector from the intersection point to the viewer.
     * @param lightSources The light sources in the scene.
     * @param ambientLight The ambient light color.
     * @return The color at the intersection point.
     */
    Color getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const override;
};

/**
 * @struct Scaling
 * @brief A class representing a scaling transformation.
 */
struct Scaling{
    vector<int> factors; ///< The scaling factors.
    Sphere subject; ///< The sphere to be scaled.

    /**
     * @brief Default constructor.
     */
    Scaling();

    /**
     * @brief Parameterized constructor.
     * @param scl JSON value to initialize the scaling.
     */
    Scaling(Json::Value scl);
};

/**
 * @struct HalfSpace
 * @brief A class representing a half-space object.
 */
struct HalfSpace : Object{
    Point position; ///< The position of the half-space.
    Vector normal; ///< The normal vector of the half-space.
    int index; ///< The index of the half-space.
    Color color; ///< The color of the half-space.

    /**
     * @brief Default constructor.
     */
    HalfSpace();

    /**
     * @brief Parameterized constructor.
     * @param hs JSON value to initialize the half-space.
     */
    HalfSpace(Json::Value hs);
    
    /**
     * @brief Checks for intersection with a ray.
     * @param s The starting point of the ray.
     * @param d The direction vector of the ray.
     * @param intersection The point of intersection (if any).
     * @return True if the ray intersects the half-space, false otherwise.
     */
    bool intersect(const Point& s, const Vector& d, Point& intersection) const override;
    
    /**
     * @brief Gets the color at the intersection point.
     * @param intersection The point of intersection.
     * @param viewDir The direction vector from the intersection point to the viewer.
     * @param lightSources The light sources in the scene.
     * @param ambientLight The ambient light color.
     * @return The color at the intersection point.
     */
    Color getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const override;
};

struct Translation{
    vector<double> factors;
    HalfSpace subject;

    Translation();
    Translation(Json::Value trnsl);
};

struct Rotation{
    double angle;
    Vector direction;
    Sphere subject;

    Rotation();
    Rotation(Json::Value rot);
};

struct Union{
    Scaling scaling;
    Translation translation;

    Union();
    Union(Json::Value un);
};

struct Intersection{
    Scaling scaling;
    Translation translation;

    Intersection();
    Intersection(Json::Value intrs);
};

struct Difference{
    Scaling scaling;
    Translation translation;

    Difference();
    Difference(Json::Value diff);
};


#endif