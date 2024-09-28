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

vector<double>& operator+=(std::vector<double>& lhs, const std::vector<double>& rhs) {
    if (lhs.size() != rhs.size()) {
        throw std::invalid_argument("Vectors must be of the same size");
    }

    for (size_t i = 0; i < lhs.size(); ++i) {
        lhs[i] += rhs[i];
    }

    return lhs;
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


Color traceRay(Ray ray, const vector<Object*>& objects, const vector<Source>& lightSources, const vector<Color>& ambientLight){
    Point intersection;
    Object* hitObject = nullptr;
    double closestT = std::numeric_limits<double>::max();
    int index = -1;

    // Find closest intersection
    for (size_t i = 0; i < objects.size(); ++i) {
        Point tempIntersection;
        if (objects[i]->intersect(ray.origin, ray.direction, tempIntersection)) {
            double tX = std::numeric_limits<double>::max();
            double tY = std::numeric_limits<double>::max();
            double tZ = std::numeric_limits<double>::max();

            if (ray.direction.coordinates[0] != 0) {
                tX = (tempIntersection.coordinates[0] - ray.origin.coordinates[0]) / ray.direction.coordinates[0];
            }
            if (ray.direction.coordinates[1] != 0) {
                tY = (tempIntersection.coordinates[1] - ray.origin.coordinates[1]) / ray.direction.coordinates[1];
            }
            if (ray.direction.coordinates[2] != 0) {
                tZ = (tempIntersection.coordinates[2] - ray.origin.coordinates[2]) / ray.direction.coordinates[2];
            }

            // Choose the smallest positive t
            double t = std::min({tX, tY, tZ}, [](double a, double b) {
                return (a > 0 && a < b) || b <= 0;
            });

            if (t > 0 && t < closestT) {
                closestT = t;
                intersection = tempIntersection;
                hitObject = objects[i];
                index = i;
            }
        }
    }

    //return def color of no hit
    if (!hitObject){
        return Color(); //default color (black)
    }

    //calculate view direction (from intersection point to viewer)
    Vector viewDir = getViewDirection(intersection, ray.origin);

    //initialize the color at the intersection with ambient contribution
    Color finalColor;
    
    //Check if the hit object is a sphere
    Sphere* sphere = dynamic_cast<Sphere*>(hitObject);
    if (sphere) {
        // cout << "sphere intersected " << endl;
        finalColor = sphere->getColorAtInter(intersection, viewDir, lightSources, ambientLight[index]);


        //Iterate over light sources to add diffuse and specular components
        for (const auto& light : lightSources) {
            //calculate light direction
            Vector lightDir = getVec(light.position, intersection).unit();

            // calculate diffuse lighting (based on Lambert's cosine law)
            Color diffuseComp = sphere->color.calculateDiffuse(Color(light.intensity), lightDir, getVec(intersection, sphere->position).unit());
            for(int i = 0; i < 3; ++i){
                finalColor.diffuse[i] += diffuseComp.diffuse[i]; //Accumulate diffuse light contribution
            }

            //calculate specular lighting
            Vector reflectDir = (getVec(intersection, sphere->position).unit() * (2 * getVec(intersection, sphere->position).unit().scalar(lightDir)) - lightDir).unit();
            Color specularComp = sphere->color.calculateSpecular(Color(light.intensity), reflectDir, viewDir);
            for(int i = 0; i < 3; ++i){
                finalColor.specular[i] += specularComp.specular[i]; //Accumulate specular light contribution
            }

            //shadow ray tracing
            if(isInShadow(intersection, light, objects, sphere)){
                for(int i = 0; i < 3; ++i){
                    finalColor.ambient[i] *= 0;
                    finalColor.diffuse[i] *= 0; //half the intensity
                    finalColor.specular[i] *= 0;
                }
                continue; //skips to the next light source if this one is blocked
            }

            // else{
            // cout << "intersection not in shadow" << endl;
            // }
        }
    }

    //Checks if the hit object is a half space
    HalfSpace* halfSpace = dynamic_cast<HalfSpace*>(hitObject);
    if (halfSpace){
        // std::cout << "HalfSpace intersected at: " << intersection.coordinates[0] << ", " << intersection.coordinates[1] << ", " << intersection.coordinates[2] << std::endl;
        finalColor = halfSpace->getColorAtInter(intersection, viewDir, lightSources, ambientLight[index]);
        // cout << "final color:" << finalColor << endl;

        //iterates over all light sources;
        for (const auto& light : lightSources) {
            //calculate light direction
            Vector lightDir = getVec(light.position, intersection).unit();

            // calculate diffuse lighting (based on Lambert's cosine law)
            Color diffuseComp = halfSpace->color.calculateDiffuse(Color(light.intensity), lightDir, halfSpace->normal.unit());
            for(int i = 0; i < 3; ++i){
                finalColor.diffuse[i] += diffuseComp.diffuse[i]; //Accumulate diffuse light contribution
            }

            //calculate specular lighting
            Vector reflectDir = (halfSpace->normal.unit() * (2 * halfSpace->normal.unit().scalar(lightDir)) - lightDir).unit();
            Color specularComp = halfSpace->color.calculateSpecular(Color(light.intensity), reflectDir, viewDir);
            for(int i = 0; i < 3; ++i){
                finalColor.specular[i] += specularComp.specular[i]; //Accumulate specular light contribution
            }

            //shadow ray tracing
            if(isInShadow(intersection, light, objects, halfSpace)){
                for(int i = 0; i < 3; ++i){
                    finalColor.ambient[i] *= 0;
                    finalColor.diffuse[i] *= 0; //half the intensity
                    finalColor.specular[i] *= 0;
                }
                continue; //skips to the next light source if this one is blocked
            }

            // else{
            // cout << "intersection not in shadow" << endl;
            // }
        }
    }
    // cout << finalColor << endl;
    return finalColor;
}


// bool isInShadow(const Point& intersection, const Source& light, const vector<Object*>& objects, const Object* hitObject) {
//     // Calculate light direction and start a little offset to avoid self-intersection
//     Vector lightDir = getVec(light.position, intersection).unit();  //calculates light.position - intersection
//     Point shadowRayOrigin = intersection + lightDir * 1e-4; // Offset to avoid shadow acne
//     Ray shadowRay(shadowRayOrigin, lightDir);

//     //Iterate over all objects to check for intersection with the shadow ray
//     for (const auto& object : objects) {
//         if(object == hitObject) continue;

//         Point shadowIntersection;
//         bool intersects = false;

//         //Check for intersection with each object type
//         if (Sphere* sphere = dynamic_cast<Sphere*>(object)) {
//             intersects = sphere->intersect(shadowRay.origin, shadowRay.direction, shadowIntersection);
//         } else if (HalfSpace* hs = dynamic_cast<HalfSpace*>(object)) {
//             intersects = hs->intersect(shadowRay.origin, shadowRay.direction, shadowIntersection);
//         }

//         if (intersects) {
//             cout << "Intersection with Object at: " << shadowIntersection << endl;

//             //Calculate distance from shadow ray origin to shadow intersection and light source
//             double distToShadow = (shadowIntersection - shadowRay.origin).norm(); 
//             double distToLight = (light.position - shadowRay.origin).norm();

//             cout << "Distance to Shadow Intersection: " << distToShadow << endl;
//             cout << "Distance to Light Source: " << distToLight << endl;

//             //Check if the intersection is between the intersection point and the light source
//             if (distToShadow < distToLight) {
//                 return true; //There is an object blocking the light source
//             }
//         }
//     }

//     return false; //No object blocks the light source
// }

bool isInShadow(const Point& intersection, const Source& light, const vector<Object*>& objects, const Object* hitObject) {
    // Cast a ray from the intersection point towards the light source
    Ray shadowRay(intersection, getVec(light.position, intersection).unit());

    for (const auto& object : objects) {
        // Skip the current object being tested (as it should not block its own light)
        if (object == hitObject) {
            // cout << "same object" << endl;
            continue;
        }

        Point shadowIntersection;
        if (object->intersect(shadowRay.origin, shadowRay.direction, shadowIntersection)) {
            // Calculate t value for the shadow ray
            Vector toLight = getVec(light.position, shadowRay.origin).unit();
            double tLight = (shadowIntersection - shadowRay.origin).norm();
            double tMax = (light.position - shadowRay.origin).norm();

            // If tLight is less than tMax, there is an object between the intersection point and the light source
            if (tLight > 0 && tLight < tMax) {
                cout << "in shadow" << endl;
                return true; // Object is in shadow
            }
        }
    }

    return false; // No objects block the light
}

double colorComb(const double& one, const double& two){
    return 1 - (1 - one) * (1 - two);
}
