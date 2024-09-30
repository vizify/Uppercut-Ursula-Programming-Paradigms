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
    Point intersection = Point();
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
                    finalColor.ambient[i] *= 0.5;
                    finalColor.diffuse[i] *= 0.5; //half the intensity
                    finalColor.specular[i] *= 0.5;
                }
                continue; //skips to the next light source if this one is blocked
            }
        }
    }

    //Checks if the hit object is a half space
    HalfSpace* halfSpace = dynamic_cast<HalfSpace*>(hitObject);
    if (halfSpace){
        finalColor = halfSpace->getColorAtInter(intersection, viewDir, lightSources, ambientLight[index]);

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
                cout << finalColor.ambient[0] << ", " << finalColor.ambient[1] << ", " << finalColor.ambient[2] << endl;
                for(int i = 0; i < 3; ++i){
                    finalColor.ambient[i] *= 0.5;
                    finalColor.diffuse[i] *= 0.5;
                    finalColor.specular[i] *= 0.5;
                }
                continue; //skips to the next light source if this one is blocked
            }
        }
    }
    return finalColor;
}

bool isInShadow(const Point& intersection, const Source& light, const vector<Object*>& objects, const Object* hitObject) {
    // Cast a ray from the intersection point towards the light source
    Ray shadowRay(intersection, getVec(light.position, intersection).reverse().unit());
    double tMax = (light.position - shadowRay.origin).norm();

    for (const auto& object : objects) {
        // Skip the current object being tested (as it should not block its own light)
        if (object == hitObject) {
            continue;
        }
        Point shadowIntersection;
        if (object->intersect(shadowRay.origin, shadowRay.direction, shadowIntersection)) {
            // cout << "intersected lol" << endl;
            // if(dynamic_cast<const HalfSpace*> (hitObject)){
            //     cout << "HS" << endl;
            // }

            // Compute the distance between the intersection and the shadow ray origin
            double tLight = (shadowIntersection - shadowRay.origin).norm();

            // cout << tLight << endl;

            // If tLight is less than tMax, there is an object between the intersection point and the light source
            if (tLight > 0 && tLight < tMax) {
                // cout << "in shadow" << endl;
                return true; // Object is in shadow
            }
            // return true;
        }
    }

    return false; // No objects block the light
}

double colorComb(const double& one, const double& two){
    return 1 - (1 - one) * (1 - two);
}

Object* parseObject(const Json::Value& obj);

Object* handleTransformation(const Json::Value& transform) {
    if (transform.isMember("scaling")) {
        // Check if "scaling" is an array
        const Json::Value scalingTransforms = transform["scaling"];
        Object* baseObject = nullptr;

        // If "scaling" is an array, handle each scaling transformation sequentially
        if (scalingTransforms.isArray()) {
            // cout << "scalingTransform is an array" << endl;
            for (const auto& scalingTransform : scalingTransforms) {
                const Json::Value subject = scalingTransform["subject"];
                Vector factors(1, 1, 1);

                // Parse the scaling factors into a vector
                for (size_t i = 0; i < scalingTransform["factor"].size(); ++i) {
                    factors.coordinates[i] = scalingTransform["factor"][static_cast<unsigned> (i)].asDouble();
                }
                cout << "vector: " << factors << endl;

                // Create the base object from the subject
                baseObject = parseObject(subject);
                
                // Apply the scaling factor if the object is a Sphere
                if (Sphere* sphere = dynamic_cast<Sphere*>(baseObject)) {
                    // cout << "sphere" << endl;
                    sphere->scalingFactor = factors;
                    cout << "scaling: " << sphere->scalingFactor << endl;
                }
            }
        } else {
            // Handle the case where "scaling" is a single object
            const Json::Value subject = scalingTransforms["subject"];
            Vector factors;
            
            for (const auto& factor : scalingTransforms["factor"]) {
                factors.coordinates.push_back(factor.asDouble());
            }

            baseObject = parseObject(subject);
            
            if (Sphere* sphere = dynamic_cast<Sphere*>(baseObject)) {
                // cout << "sphere" << endl;
                sphere->scalingFactor = factors;
            }
        }

        return baseObject;
    // if (transform.isMember("scaling")) {
    //     const Json::Value scalingTransform = transform["scaling"];
    //     const Json::Value subject = scalingTransform["subject"];
    //     std::vector<double> factors;
        
    //     for (const auto& factor : scalingTransform["factor"]) {
    //         factors.push_back(factor.asDouble());
    //     }

    //     // Create the base object (e.g., a Sphere or HalfSpace)
    //     Object* baseObject = parseObject(subject);
        
    //     // Apply the scaling factor if the object is a Sphere
    //     if (Sphere* sphere = dynamic_cast<Sphere*>(baseObject)) {
    //         sphere->scaling(factors);
    //     }

    //     return baseObject;

    } else if (transform.isMember("translation")) {
        return parseObject(transform["translation"]["subject"]);
    } else if (transform.isMember("rotation")) {
        return parseObject(transform["rotation"]["subject"]);
    }
    return nullptr;
}

Object* parseObject(const Json::Value& obj) {
    if (obj.isMember("sphere")) {
        // cout << "sphere" << endl;
        return new Sphere(obj["sphere"]);
    } else if (obj.isMember("halfSpace")) {
        return new HalfSpace(obj["halfSpace"]);
    }else {
        return handleTransformation(obj);
    }
}

Vector transformNormal(const Vector& normal, const Vector& scalingFactor) {
    // Inverse of the scaling factors
    Vector invScale(1.0 / scalingFactor.coordinates[0], 
                    1.0 / scalingFactor.coordinates[1], 
                    1.0 / scalingFactor.coordinates[2]);

    // Apply the inverse transpose scaling transformation
    Vector transformedNormal(normal.coordinates[0] * invScale.coordinates[0],
                             normal.coordinates[1] * invScale.coordinates[1],
                             normal.coordinates[2] * invScale.coordinates[2]);

    // Normalize the transformed normal
    return transformedNormal.unit();
}