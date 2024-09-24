#include <limits>
#include <vector>
#include <cassert>
#include <iostream>

#include "nonmem.hpp"

using std::cout, std::endl;

//Operator overloading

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

//methods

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
        // cout << "Checking shadow for light at position: " << light.position.coordinates[0] << ", " << light.position.coordinates[1] << ", " << light.position.coordinates[2] << endl;
        if(isInShadow(intersection, light, objects, hitObject)){
            // cout << "Intersection is in shadow." << endl;
            colorAtInter.diffuse *= 0.5;
            colorAtInter.specular *= 0.5;
        }
        else{
            // cout << "Intersection is not in shadow." << endl;
        }
    }
    return colorAtInter;
}

bool isInShadow(const Point& intersection, const Source& light, const vector<Object*>& objects, const Object* hitObject){
    Vector lightDir = getVec(intersection, light.position).unit();
    Point shadowRayOrigin = intersection + lightDir * 1e-4;
    Ray shadowRay(intersection, lightDir);

    for(const auto& object : objects){
        Point shadowIntersection;
        if(object != hitObject && object->intersect(shadowRay.origin, shadowRay.direction, shadowIntersection)){
            return true;
        }
    }
    return false;
}