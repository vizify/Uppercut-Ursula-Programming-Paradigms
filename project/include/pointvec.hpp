/**
 * @file pointvec.hpp
 * @brief Defines the Point and Vector structs and their associated methods for 3D geometric operations.
 *
 * This header file provides the Point and Vector structs, which encapsulate the properties and operations
 * for 3D points and vectors in homogeneous coordinates. It includes various methods for vector arithmetic,
 * scalar products, normalization, and point arithmetic. These structs are designed to be used in conjunction
 * with ray tracing algorithms and other 3D geometric computations.
 */

#ifndef POINTVEC_HPP
#define POINTVEC_HPP

#include <vector>
#include <iostream>
#include <cmath>

using std::vector, std::cout, std::endl;

/**
 * @struct Vector
 * @brief A struct representing a 3D vector.
 *
 * This struct models a 3D vector in homogeneous coordinates. It provides various
 * operations for vector arithmetic, scalar products, normalization, and reflection/refraction.
 */
struct Vector{
    /**
     * @brief Coordinates of the vector.
     *
     * The vector contains four components where the first three represent the x, y, and z
     * coordinates, and the fourth is used for homogeneous coordinates (typically set to 0 for vectors).
     */
    vector<double> coordinates;

    /**
     * @brief Default constructor.
     *
     * Initializes the vector with all components set to 0.
     */
    Vector();

    /**
     * @brief Parameterized constructor.
     * 
     * Initializes the vector with the specified x, y, and z coordinates.
     * 
     * @param a The x-coordinate.
     * @param b The y-coordinate.
     * @param c The z-coordinate.
     */
    Vector(double a, double b, double c);

    /**
     * @brief Multiplies the vector by a scalar.
     *
     * Multiplies each component of the vector by the specified scalar value.
     * 
     * @param n The scalar value.
     * @return The resulting scaled vector.
     */
    Vector operator * (const double& n) const;

    /**
     * @brief Subtracts another vector from this vector.
     *
     * Performs component-wise subtraction between this vector and another vector.
     * 
     * @param other The vector to subtract.
     * @return The resulting vector after subtraction.
     */
    Vector operator - (const Vector& other) const;

    /**
     * @brief Adds another vector to this vector.
     *
     * Performs component-wise addition between this vector and another vector.
     * 
     * @param other The vector to add.
     * @return The resulting vector after addition.
     */
    Vector operator + (const Vector& other) const;

    /**
     * @brief Outputs the vector to an output stream.
     *
     * This function allows a vector to be printed to the standard output or any other output stream.
     * 
     * @param out The output stream.
     * @param vec The vector to output.
     * @return The output stream.
     */
    friend std::ostream& operator <<(std::ostream& out, const Vector& vec);

    /**
     * @brief Computes the dot product (scalar product) with another vector.
     *
     * The scalar product is the sum of the component-wise multiplications of two vectors.
     * 
     * @param other The other vector.
     * @return The scalar product of the two vectors.
     */
    double scalar(const Vector& other) const;

    /**
     * @brief Computes the norm (magnitude) of the vector.
     *
     * The norm is the length of the vector, computed as the square root of the scalar product of the vector with itself.
     * 
     * @return The norm of the vector.
     */
    double norm() const;

    /**
     * @brief Computes the unit vector (normalized vector).
     *
     * Normalizes the vector to a unit length by dividing each component by the vector's norm.
     * Throws a runtime error if the norm is zero (cannot normalize a zero vector).
     * 
     * @return The unit vector.
     */
    Vector unit()const;

    /**
     * @brief Reverses the direction of the vector.
     *
     * Negates all components of the vector, effectively reversing its direction.
     * 
     * @return The reversed vector.
     */
    Vector reverse() const;
};

/**
 * @struct Point
 * @brief A struct representing a 3D point.
 *
 * This struct models a 3D point in homogeneous coordinates. It provides various
 * operations for point arithmetic, scalar products, and distance calculations.
 */
struct Point{
    /**
     * @brief Coordinates of the point.
     *
     * The point contains four components where the first three represent the x, y, and z coordinates,
     * and the fourth is used for homogeneous coordinates (typically set to 1 for points).
     */
    vector<double> coordinates;

    /**
     * @brief Default constructor.
     *
     * Initializes the point at the origin (0, 0, 0).
     */
    Point();

    /**
     * @brief Parameterized constructor.
     * 
     * Initializes the point with the specified x, y, and z coordinates.
     * 
     * @param x The x-coordinate.
     * @param y The y-coordinate.
     * @param z The z-coordinate.
     */
    Point(double x, double y, double z);

    /**
     * @brief Outputs the point to an output stream.
     *
     * This function allows a point to be printed to the standard output or any other output stream.
     * 
     * @param out The output stream.
     * @param vec The point to output.
     * @return The output stream.
     */
    friend std::ostream& operator <<(std::ostream& out, const Point& vec);

    /**
     * @brief Subtracts another point from this point.
     *
     * Performs component-wise subtraction between this point and another point.
     * 
     * @param other The point to subtract.
     */
    void operator -= (const Point& other);

    /**
     * @brief Adds another point to this point.
     *
     * Performs component-wise addition between this point and another point.
     * 
     * @param other The point to add.
     */
    void operator += (const Point& other);

    /**
     * @brief Adds another point to this point and returns the result.
     *
     * Performs component-wise addition between this point and another point, and returns the resulting point.
     * 
     * @param other The point to add.
     * @return The resulting point after addition.
     */
    Point operator + (const Point& other) const;

    /**
     * @brief Subtracts another point from this point and returns the result.
     *
     * Performs component-wise subtraction between this point and another point, and returns the resulting point.
     * 
     * @param other The point to subtract.
     * @return The resulting point after subtraction.
     */
    Point operator - (const Point& other) const;

    /**
     * @brief Adds a vector to this point and returns the result.
     *
     * Performs component-wise addition of the vector's components to this point's components.
     * 
     * @param vec The vector to add.
     * @return The resulting point after addition.
     */
    Point operator + (const Vector& vec) const;

    /**
     * @brief Computes the dot product (scalar product) with another point.
     *
     * The scalar product is the sum of the component-wise multiplications of two points.
     * 
     * @param other The other point.
     * @return The scalar product of the two points.
     */
    double scalar(const Point& other) const;

    /**
     * @brief Computes the norm (magnitude) of the point.
     *
     * The norm is the distance
     * from the origin to the point, computed as the square root of the scalar product of the point with itself.
     * 
     * @return The norm (magnitude) of the point.
     */
    double norm() const;
};

#endif // POINTVEC_HPP
