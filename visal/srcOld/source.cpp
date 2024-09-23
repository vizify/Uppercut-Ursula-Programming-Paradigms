#include <vector>
#include <limits>
#include <cassert>
#include <algorithm>

#include "screen.hpp"
#include "pointvec.hpp"
#include "ray.hpp"
#include "object.hpp"
#include "source.hpp"
#include "nonmem.hpp"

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

vector<double> operator *(const vector<double>& vec, const double& scalar){
    vector<double> res(vec.size());
    std::transform(vec.begin(), vec.end(), res.begin(), [scalar](double val){
        return val * scalar;
    });
    return res;
}

vector<double>& operator*=(vector<double>& vec, double scalar) {
    std::transform(vec.begin(), vec.end(), vec.begin(), [scalar](double& val) {
        return val * scalar;
    });
    return vec;
}

vector<double> operator*(const vector<double>& vec, const vector<double>& vec2) {
    vector<double> res(vec.size());
    for (size_t i = 0; i < vec.size() && i < vec2.size(); ++i) {
        res[i] = vec[i] * vec2[i];
    }
    return res;
}

vector<double>& operator*=(vector<double>& vec, const vector<double>& vec2) {
    vec = vec * vec2;
    return vec;
}

std::ostream& operator<< (std::ostream& out, const Point& vec){
        out << "[" << vec.coordinates[0] << ", " << vec.coordinates[1] << ", " << vec.coordinates[2] << "]";
        return out;
}

std::ostream& operator<< (std::ostream& out, const Vector& vec){
        out << "[" << vec.coordinates[0] << ", " << vec.coordinates[1] << ", " << vec.coordinates[2] << "]";
        return out;
}

Vector getVec(const Point& a, const Point& b){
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

Point calculatePixPos(const Screen& screen, int x, int y){
        double pixelWidth = 1.0 / screen.dpi;
    double pixelHeight = 1.0 / screen.dpi;

    double screenX = screen.position.coordinates[0] + (x + 0.5) * pixelWidth;
    double screenY = screen.position.coordinates[1] + (y + 0.5) * pixelHeight;
    double screenZ = screen.position.coordinates[2];
    
    return Point(screenX, screenY, screenZ);
}

Color traceRay(Ray ray, const vector<Object*>& objects, const vector<Source>& lightSources, const Color& ambientLight){
    Point intersection;
    Object* hitObject = nullptr;
    double closestT = std::numeric_limits<double>::max();

    //find closest intersection
    for(const auto& object:objects){
        Point tempIntersection;
        if(object->intersect(ray.origin, ray.direction, tempIntersection)){
            double t = (tempIntersection.coordinates[0] - ray.origin.coordinates[0] / ray.direction.coordinates[0]);
            if(t < closestT){
                closestT = t;
                intersection = tempIntersection;
                hitObject = object;
            }
        }
    }

    //return def color of no hit
    if (!hitObject){
        return Color();
    }

    //calculate color at intersection point
    Vector viewDir = getViewDirection(intersection, ray.origin);
    Color colorAtInter = hitObject->getColorAtInter(intersection, viewDir, lightSources, ambientLight);

    //shadow ray tracing
    for(const auto& light : lightSources){
        if(isInShadow(intersection, light, objects, hitObject)){
            colorAtInter.diffuse *= 0.5;
            colorAtInter.specular *= 0.5;
        }
    }
    return colorAtInter;
}

bool isInShadow(const Point& intersection, const Source& light, const vector<Object*>& objects, const Object* hitObject){
    Vector lightDir = getVec(intersection, light.position).unit();
    Ray shadowRay(intersection, lightDir);

    for(const auto& object : objects){
        Point shadowIntersection;
        if(object != hitObject && object->intersect(shadowRay.origin, shadowRay.direction, shadowIntersection)){
            return true;
        }
    }
    return false;
}

void renderScene(Screen& screen, const vector<Object*>& objects, const vector<Source>& lightSources, const Color& ambientLight){
    int width = screen.dimensions[0] * screen.dpi;
    int height = screen.dimensions[1] * screen.dpi;

    for(int y = 0; y < height; ++y){
        for(int x = 0; x < width; ++x){
            //calculate the pos of pixels in the screen
            Point pixelPosition = calculatePixPos(screen, x, y);
            //generate a ray through the pixel
            Ray ray(screen.observer, getRayDir(screen.observer, pixelPosition));
            //trace ray and set the color of the pixel
            Color pixelColor = traceRay(ray, objects, lightSources, ambientLight);

            //set color of pixel on the screen
            screen.setPixCol(x, y, pixelColor);
        }
    }
}

double Vector::scalar(const Vector&other)const{
    assert(sizeof(coordinates)/sizeof(coordinates[0]) == 3);
    assert(sizeof(other.coordinates)/sizeof(other.coordinates[0]==3));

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

void Screen::initPix(){
    double width = dimensions[0] * dpi;
    double height = dimensions[1] * dpi;
    pixels = vector<vector<Pixel>>(height, vector<Pixel>(width, Pixel(*this, Color(), dpi)));

    double pixelWidth = 1.0/dpi;
    double pixelHeight = 1.0/dpi;

    for(size_t i = 0; i < pixels.size(); ++i){
        for(size_t j = 0; j < pixels[i].size(); ++j){
            pixels[i][j].position.coordinates[0] += j * pixelWidth;
            pixels[i][j].position.coordinates[1] += i * pixelHeight;
        }
    }
}

void Screen::setPixCol(int x, int y, const Color& color){
    if (x >= 0 && x < dimensions[0]*dpi && y >= 0 && y < dimensions[1]*dpi){
        pixels[y][x].color = color;
    }
}

Color Screen::getPixCol(int x, int y) const{
    if(x >= 0 && x < dimensions[0]*dpi && y >= 0 && y < dimensions[1]*dpi){
        return pixels[y][x].color;
    }
    return Color(); //returns default color for out of bound
}

Color Color::calculateAmbient(const Color& ambientLight) const{
    Color result;
    result.ambient.resize(3);

    // Debug print statements
    // std::cout << "Current ambient: ";
    // for (const auto& val : ambient) {
    //     std::cout << val << " ";
    // }
    // std::cout << std::endl;

    // std::cout << "Ambient light: ";
    // for (const auto& val : ambientLight.ambient) {
    //     std::cout << val << " ";
    // }
    // std::cout << std::endl;

    for(int i = 0; i < 3; ++i){
        result.ambient[i] = ambient[i] * ambientLight.ambient[i];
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
    //cout << "got position" << endl;
    double d_sc = d.scalar(sc);
    double sc_ns = sc.scalar(sc);
    double discrim = radius * radius + d_sc * d_sc - sc_ns;
    cout << "discrim: " << discrim << endl;

    if (discrim < 0){
        return false;
    } else{
        double sqrt_discrim = sqrt(discrim);
        double t1 = d_sc + sqrt_discrim;
        double t2 = d_sc - sqrt_discrim;

        double t = (t1 > 0 && t2 > 0) ? std::min(t1, t2) : std::max(t1, t2);
        if (t > 0){
            intersection = std::move(Point(s.coordinates[0] + t * d.coordinates[0], 
                                s.coordinates[1] + t * d.coordinates[1], 
                                s.coordinates[2] + t * d.coordinates[2]));
            cout << "intersected" << endl;
            return true;
        }
        cout << "not intersected" << endl;
        return false;
    }
}

Color Sphere::getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const{
    Color resultColor;
    //Color colorAtInter = hitObject->getColorAtInter(intersection, viewDir, lightSources, ambientLight);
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

Color HalfSpace::getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const{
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

Point Ray::at(double t) const{
    return Point(origin.coordinates[0] + t *direction.coordinates[0],
                origin.coordinates[1] + t *direction.coordinates[1],
                origin.coordinates[2] + t *direction.coordinates[2]);
}