#include <cassert>

#include "object.hpp"
#include "nonmem.hpp"

//Object

Object::~Object(){}

//Halfspace

HalfSpace::HalfSpace():position(Point()), normal(Vector()), index(0), color(Color()){}
HalfSpace::HalfSpace(Json::Value hs):index(hs["index"].asInt()), color(Color(hs["color"])){
    position = Point(hs["position"][0].asDouble(),
                    hs["position"][1].asDouble(),
                    hs["position"][2].asDouble());
    normal = Vector(hs["normal"][0].asDouble(),
                    hs["normal"][1].asDouble(),
                    hs["normal"][2].asDouble());
}

bool HalfSpace::intersect(const Point& s, const Vector& d, Point& intersection) const {
    //Compute the dot product of normal and the ray direction
    double n_d = normal.scalar(d);

    //check if ray is parallel to plane
    if (std::abs(n_d) < 1e-6){
        //check if the source point S lies on the plane
        double n_s = normal.scalar(getVec(Point(), s));
        if(std::abs(n_s - normal.scalar(getVec(Point(), position))) < 1e-6){
            intersection = s; //intersection is at the ray's origin
            return true;
        }
        //otherwise, there is no intersection
        return false;
    }

    double t = (normal.scalar(getVec(Point(), position)) - normal.scalar(getVec(Point(), s))) / n_d;
    
    //check if t is positive
    if(t > 0) {
        intersection = Point(s.coordinates[0] + t * d.coordinates[0],
                            s.coordinates[1] + t * d.coordinates[1],
                            s.coordinates[2] + t * d.coordinates[2]);
        // cout << "intersected halfspace: " << intersection << endl;
        return true;
    }
    return false;
}

//Sphere

Sphere::Sphere():radius(1.0), position(Point()), index(1), color(Color()), scalingFactor(Vector(1, 1, 1)){}
Sphere::Sphere(Json::Value sph):radius(sph["radius"].asDouble()), index(sph["index"].asInt()), color(Color(sph["color"])), scalingFactor(Vector(1, 1, 1)){
    //assert(sph.isMember("position") && sph["position"].isArray() && sph["position"].size() == 3);
    position = Point(sph["position"][0].asDouble(),
                    sph["position"][1].asDouble(),
                    sph["position"][2].asDouble());
}

bool Sphere::intersect(const Point& s, const Vector& d, Point& intersection) const {
    // Apply the inverse scaling transformation to the ray origin and direction
    Vector invScale(1.0 / scalingFactor.coordinates[0], 
                    1.0 / scalingFactor.coordinates[1], 
                    1.0 / scalingFactor.coordinates[2]);
    // cout << "invScale: " << invScale  << endl;

    // Transform ray direction and origin by inverse scaling
    Point scaledOrigin(s.coordinates[0] * invScale.coordinates[0], 
                       s.coordinates[1] * invScale.coordinates[1], 
                       s.coordinates[2] * invScale.coordinates[2]);
    

    Vector scaledD(d.coordinates[0] * invScale.coordinates[0], 
                   d.coordinates[1] * invScale.coordinates[1], 
                   d.coordinates[2] * invScale.coordinates[2]);
    cout << "scaledD" << scaledD << endl;

    // Calculate the vector from the scaled ray origin to the sphere's center in scaled space
    Point scaledCenter(position.coordinates[0] * invScale.coordinates[0], 
                       position.coordinates[1] * invScale.coordinates[1], 
                       position.coordinates[2] * invScale.coordinates[2]);

    Vector scaledOriginToCenter = getVec(scaledOrigin, scaledCenter);

    // Calculate the dot products needed for the quadratic equation in the scaled space
    double d_sc = scaledD.scalar(scaledOriginToCenter);
    double sc_ns = scaledOriginToCenter.scalar(scaledOriginToCenter);

    // Calculate the discriminant of the quadratic equation
    double scaledRadius = radius;  // Adjust radius in scaled space
    double discrim = scaledRadius * scaledRadius + d_sc * d_sc - sc_ns;

    // Check for intersection
    if (discrim < 0) {
        return false;  // No intersection
    } else {
        // Calculate the two possible intersection points
        double sqrt_discrim = sqrt(discrim);
        double t1 = d_sc + sqrt_discrim;
        double t2 = d_sc - sqrt_discrim;

        // Select the closest positive intersection
        double t = (t1 > 0 && t2 > 0) ? std::min(t1, t2) : std::max(t1, t2);
        if (t > 0) {
            // Calculate the intersection point in scaled space
            Point scaledIntersection(scaledOrigin.coordinates[0] + t * scaledD.coordinates[0],
                                     scaledOrigin.coordinates[1] + t * scaledD.coordinates[1],
                                     scaledOrigin.coordinates[2] + t * scaledD.coordinates[2]);

            // Transform the intersection point back to the original coordinate space
            intersection = Point(scaledIntersection.coordinates[0] / invScale.coordinates[0],
                                 scaledIntersection.coordinates[1] / invScale.coordinates[1],
                                 scaledIntersection.coordinates[2] / invScale.coordinates[2]);
            return true;
        }
        return false;  // No positive intersection
    }
}

Color Sphere::getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const{
    Color resultColor;
    //Ambient
    resultColor = color.calculateAmbient(ambientLight);

    //Normal at intersection point
    Vector normal = getVec(position, intersection);
    normal = transformNormal(normal, scalingFactor);
    normal = normal.unit();

    //view direction (from intersection point to the viewer)
    Vector v = viewDir.unit();

    Point tempColor;
    //Iterate over light sources
    for (size_t i = 0; i < lightSources.size(); ++i){
        Vector l = getVec(intersection, lightSources[i].position).unit(); //Light direction from intersection point to light source

        Vector r = (normal * (2 * normal.scalar(l)) - l).unit(); //reflection direction

        Color diffComp = color.calculateDiffuse(Color(lightSources[i].intensity), l, normal);//diffuse component
        Color specComp = color.calculateSpecular(Color(lightSources[i].intensity), r, v);//Specular component

        for(int j = 0; j < 3; ++j){
            tempColor.coordinates[j] += colorComb(diffComp.diffuse[i], specComp.specular[i]);
        }
    }
    for(int i = 0; i < 3; ++i){
        resultColor.ambient[i] = colorComb(resultColor.ambient[i], tempColor.coordinates[i]);
    }
    return resultColor;
}

void Sphere::scaling(const vector<double>& factor){ //the vector has the size 3.
    if (factor.size() != 3) {
        throw std::invalid_argument("Scaling factor must be a vector of size 3.");
    }
    scalingFactor = Vector(factor[0], factor[1], factor[2]);
}


Color HalfSpace::getColorAtInter(const Point& intersection, const Vector& viewDir, const vector<Source>& lightSources, const Color& ambientLight) const{
    Color resultColor;

    //Ambient contribution
    resultColor = color.calculateAmbient(ambientLight);
    // cout << resultColor << endl;

    //Normal at intersection point
    Vector normal = this->normal.unit();

    //view direction (from intersection point to the viewer)
    Vector v = viewDir.unit();

    //Temporary color to accumulate colors
    Point tempColor;

    //Iterate over light sources
    for (size_t i = 0; i < lightSources.size(); ++i){
        Vector l = getVec(intersection, lightSources[i].position).unit(); // Light direction from intersection point to light source

        Vector r = (normal * (2 * normal.scalar(l)) - l).unit(); // Reflection direction

        //calculate Diffuse and Specular components
        Color diffComp = color.calculateDiffuse(Color(lightSources[i].intensity), l, normal); // Diffuse component
        Color specComp = color.calculateSpecular(Color(lightSources[i].intensity), r, v); // Specular component
        
         //Combine Diffuse and Specular contributions
        for(int j = 0; j < 3; ++j){
            tempColor.coordinates[j] += colorComb(diffComp.diffuse[i], specComp.specular[i]);
        }
    }

    // Combine ambient, diffuse, and specular components
    for (int i = 0; i < 3; ++i) {
        resultColor.ambient[i] = colorComb(resultColor.ambient[i], tempColor.coordinates[i]);
    }
    return resultColor;
}