#ifndef POINTVEC_HPP
#define POINTVEC_HPP

#include <vector>
#include <iostream>
#include <cmath>

using std::vector, std::cout, std::endl;
/**
 * @struct Vector
 * @brief A struct representing a 3D vector.
 */

struct Vector{
    /**
     * @brief Coordinates of the vector.
     */
    vector<double> coordinates;

    /**
     * @brief Default constructor.
     */
    Vector();

    /**
     * @brief Parameterized constructor.
     * @param a The x-coordinate.
     * @param b The y-coordinate.
     * @param c The z-coordinate.
     */

    Vector(double a, double b, double c);

    /**
     * @brief Multiplies the vector by a scalar.
     * @param n The scalar value.
     * @return The resulting vector.
     */
    Vector operator * (const double& n) const;

    /**
     * @brief Subtracts another vector from this vector.
     * @param other The vector to subtract.
     * @return The resulting vector.
     */
    Vector operator - (const Vector& other) const;

    /**
     * @brief Adds another vector to this vector.
     * @param other The vector to add.
     * @return The resulting vector.
     */
    Vector operator + (const Vector& other) const;

    /**
     * @brief Outputs the vector to an output stream.
     * @param out The output stream.
     * @param vec The vector to output.
     * @return The output stream.
     */   
    friend std::ostream& operator <<(std::ostream& out, const Vector& vec);
    
    /**
     * @brief Computes the dot product (scalar product) with another vector.
     * @param other The other vector.
     * @return The dot product.
     */  
    double scalar(const Vector& other) const;

    /**
     * @brief Computes the norm (magnitude) of the vector.
     * @return The norm of the vector.
     */ 
    double norm() const;

    /**
     * @brief Computes the unit vector (normalized vector).
     * @return The unit vector.
     */
    Vector unit()const;

    /**
     * @brief Computes the reflection of the vector with respect to a normal.
     * @param normal The normal vector.
     * @return The reflected vector.
     */
    Vector reflect(const Vector& normal) const;

    /**
     * @brief Computes the refraction of the vector with respect to a normal.
     * @param normal The normal vector.
     * @param n The refractive index of the current medium.
     * @param nPr The refractive index of the other medium.
     * @return The refracted vector.
     */
    Vector refract(const Vector& normal, double n, double nPr) const;
    /**
     * @brief Reverses the direction of the vector.
     * @return The reversed vector.
     */
    Vector reverse()const ;
};

/**
 * @struct Point
 * @brief A struct representing a 3D point.
 */
struct Point{
    /**
     * @brief Coordinates of the point.
     */
    vector<double> coordinates;

    /**
     * @brief Default constructor.
     */
    Point();

    /**
     * @brief Parameterized constructor.
     * @param x The x-coordinate.
     * @param y The y-coordinate.
     * @param z The z-coordinate.
     */
    Point(double x, double y, double z);

    /**
     * @brief Outputs the point to an output stream.
     * @param out The output stream.
     * @param vec The point to output.
     * @return The output stream.
     */
    friend std::ostream& operator <<(std::ostream& out, const Point& vec);

    /**
     * @brief Subtracts another point from this point.
     * @param other The point to subtract.
     */
    void operator-= (const Point& other);

    /**
     * @brief Adds another point to this point.
     * @param other The point to add.
     */ 
    void operator+= (const Point& other);

    /**
     * @brief Adds another point to this point.
     * @param other The point to add.
     * @return The resulting point.
     */
    Point operator+ (const Point& other) const;

    /**
     * @brief Subtracts another point from this point.
     * @param other The point to subtract.
     * @return The resulting point.
     */
    Point operator - (const Point& other) const;

    /**
     * @brief Adds a vector to this point.
     * @param other The vector to add.
     * @return The resulting point.
     */
    Point operator+ (const Vector& other) const;

    /**
     * @brief Computes the dot product (scalar product) with another point.
     * @param other The other point.
     * @return The dot product.
     */
    double scalar(const Point& other) const;

    /**
     * @brief Computes the norm (magnitude) of the point.
     * @return The norm of the point.
     */
    double norm() const;
};

#endif