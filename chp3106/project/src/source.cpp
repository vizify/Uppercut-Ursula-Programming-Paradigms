#include "screen.hpp"
#include "pointvec.hpp"


Vector getVec(Point a, Point b){
    Point res = a;
    res -= b;
    return Vector(res.coordinates[0], res.coordinates[1], res.coordinates[2]);
}

Vector getViewDirection(const Point& intersection, const Point& rayOrigin){
    return getVec(intersection, rayOrigin).unit();
}

Vector getRayDir(const Point& observer, const Point& screenPosition){
    return getVec(observer, screenPosition).unit();
}

void Point::operator-=(const Point& other){
    for(int i = 0; i < 3; i++){
        this->coordinates[i] -= other.coordinates[i];
    }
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

double Vector::scalar(const Vector&other)const{
    double res = 0;
    for(int i = 0; i < 3; i++){
        res += this->coordinates[i]*other.coordinates[i];
    }
    return res;
}

double Vector::norm()const{
    return sqrt(scalar(*this));
}

Vector Vector::unit()const{
    double n = norm();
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

Color Color::calculateAmbient(const Color& ambientLight) const{
    Color result;
    for(int i = 0; i < 3; ++i){
        result.ambient.push_back(ambient[i] * ambientLight.ambient[i]);
    }
    return result;
}

Color Color::calculateDiffuse(const Color& lightColor, const Vector& l, const Vector&n) const{
    Color result;
    double l_n = std::max(0.0, l.scalar(n));
    for(int i = 0; i < 3; ++i){
        result.diffuse.push_back(diffuse[i] * lightColor.diffuse[i] * l_n);
    }
    return result;
}

Color Color::calculateSpecular(const Color& lightColor, const Vector& r, const Vector& v) const{
    Color result;
    double r_v = std::max(0.0, r.scalar(v));
    double specularFactor = std::pow(r_v, shininess);
    for(int i = 0; i < 3; ++i){
        result.specular.push_back(specular[i] * lightColor.specular[i] * specularFactor);
    }
    return result;
}

bool Sphere::intersect(const Point& s, const Vector& d, Point& intersection) const {
    Vector sc = getVec(s, position);
    double d_sc = d.scalar(sc);
    double sc_ns = sc.scalar(sc);
    double discrim = radius * radius + d_sc * d_sc - sc_ns;

    if (discrim < 0){
        return false;
    } else{
        double sqrt_discrim = sqrt(discrim);
        double t1 = d_sc + sqrt_discrim;
        double t2 = d_sc - sqrt_discrim;

        double t = (t1 > 0 && t2 > 0) ? std::min(t1, t2) : std::max(t1, t2);
        if (t > 0){
            intersection = Point(s.coordinates[0] + t * d.coordinates[0], 
                                s.coordinates[1] + t * d.coordinates[1], 
                                s.coordinates[2] + t * d.coordinates[2]);
            return true;
        }
        return false;
    }
}

Color Sphere::getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const{
    Color resultColor;

    //Ambient
    resultColor = color.calculateAmbient(ambientLight);

    //Normal at intersection point
    Vector normal = getVec(intersection, position).unit();

    //view direction (from intersection point to the viewer)
    Vector v = viewDir.unit();

    //Iterate over light sources
    for (const auto& light:lightSources){
        Vector l = getVec(intersection, light.position).unit(); //Light direction from intersection point to light source

        Vector r = (normal * (2 * normal.scalar(l)) - l).unit(); //reflection direction

        Color diffComp = color.calculateDiffuse(Color(light.intensity), l, normal);//diffuse component
        for(int i = 0; i < 3; ++i){
            resultColor.diffuse[i] += diffComp.diffuse[i];
        }

        Color specComp = color.calculateSpecular(Color(light.intensity), r, v);//Specular component
        for(int i = 0; i < 3; ++i){
            resultColor.specular[i] += specComp.specular[i];
        }
    }
    return resultColor;
}

bool HalfSpace::intersect(const Point& s, const Vector& d, Point& intersection) const {
    double n_d = normal.scalar(d);

    //check if ray is parallel to plane
    if (n_d == 0){
        //check if the source point S lies on the plane
        double n_s = normal.scalar(getVec(Point(), s));
        if(n_s == normal.scalar(getVec(Point(), position))){
            intersection = s;
            return true;
        }
        return false;
    }

    double t = (normal.scalar(getVec(Point(), position)) - normal.scalar(getVec(Point(), s))) / n_d;
    
    //check if t is positive
    if(t > 0) {
        intersection = Point(s.coordinates[0] + t * d.coordinates[0],
                            s.coordinates[1] + t * d.coordinates[1],
                            s.coordinates[2] + t * d.coordinates[2]);
        return true;
    }
    return false;
}

