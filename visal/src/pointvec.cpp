#include <cassert>

#include "pointvec.hpp"

//Point

Point::Point(): coordinates{0, 0, 0, 1}{}
Point::Point(double x, double y, double z): coordinates{x, y, z, 1.0f}{}

//Vector

Vector::Vector(): coordinates(4, 0){}
Vector::Vector(double a, double b, double c): coordinates{a, b, c, 0}{}

//Operator overloading

std::ostream& operator<< (std::ostream& out, const Point& vec){
        out << "[" << vec.coordinates[0] << ", " << vec.coordinates[1] << ", " << vec.coordinates[2] << "]";
        return out;
}

std::ostream& operator<< (std::ostream& out, const Vector& vec){
        out << "[" << vec.coordinates[0] << ", " << vec.coordinates[1] << ", " << vec.coordinates[2] << "]";
        return out;
}

void Point::operator-=(const Point& other){
    for(int i = 0; i < 3; i++){
        this->coordinates[i] -= other.coordinates[i];
    }
}

void Point::operator+= (const Point& other){
    for(int i = 0; i < 3; i++){
        this->coordinates[i] += other.coordinates[i];
    }
}

Point Point::operator+ (const Point& other) const{
    Point res = *this;
    for(int i = 0; i < 3; i++){
        res.coordinates[i] += other.coordinates[i];
    } 
    return res;
}

Point Point::operator- (const Point& other) const{
    Point res = *this;
    for(int i = 0; i < 3; i++){
        res.coordinates[i] -= other.coordinates[i];
    } 
    return res;
}

Point Point::operator+ (const Vector& vec) const{
        Point res = *this;
    for(int i = 0; i < 3; i++){
        res.coordinates[i] += vec.coordinates[i];
    } 
    return res;
}

Vector Vector::operator*(const double& n) const{
    Vector res = *this;
    for(int i = 0; i < 3; i++){
        res.coordinates[i] *= n;
    }
    return res;
}

Vector Vector::operator-(const Vector& other) const{
    Vector res = *this;
    for(int i =0; i < 3; i++){
        res.coordinates[i] -= other.coordinates[i];
    }
    return res;
}

Vector Vector::operator+(const Vector& other) const{
    Vector res = *this;
    for (int i = 0; i < 3; i++){
        res.coordinates[i] += other.coordinates[i];
    }
    return res;
}

//Methods definition

double Point::scalar(const Point& other) const{
    double res = 0;
    for(size_t i = 0; i < 3; i++){
        res += this->coordinates[i]*other.coordinates[i];
    }
    return res;
}

double Point::norm() const{
    return sqrt(scalar(*this));
}

double Vector::scalar(const Vector&other)const{
    // assert(sizeof(coordinates)/sizeof(coordinates[0]) == 3);
    // assert(sizeof(other.coordinates)/sizeof(other.coordinates[0]==3));
    double res = 0;
    for(size_t i = 0; i < 3; i++){
        res += this->coordinates[i]*other.coordinates[i];
    }
    return res;
}

double Vector::norm()const{
    return sqrt(scalar(*this));
}

Vector Vector::unit()const{
    double n = norm();
    if(n == 0){
        throw std::runtime_error("zero vector cannot be normalized.");
    }
    return Vector(coordinates[0]/n, coordinates[1]/n, coordinates[2]/n);
}

Vector Vector::reflect(const Vector& normal) const{
    Vector unit_vec = unit();
    double dp = unit_vec.scalar(normal);
    return unit_vec - normal * (2 * dp);
}

Vector Vector::refract(const Vector& normal, double n, double nPr) const{
    Vector unit_vec = unit();
    double cos_i = unit_vec.scalar(normal);
    double ratio = n / nPr;
    double sin_t2 = ratio * ratio * (1.0 - cos_i * cos_i);

    if (sin_t2 > 1.0){
        return reflect(normal);
    }

    double cos_t = sqrt(1.0 - sin_t2);
    return unit_vec * ratio + normal * (ratio * cos_i - cos_t);
}

Vector Vector::reverse() const {
    Vector res;
    for(int i = 0; i < 3; ++i){
        res.coordinates[i] = -1 * this->coordinates[i];
    }
    return res;
}