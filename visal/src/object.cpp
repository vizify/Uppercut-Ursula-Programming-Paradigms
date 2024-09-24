#include <cassert>

#include "object.hpp"

//Object

Object::~Object(){}

//Intersection

Intersection::Intersection():scaling(Scaling()), translation(Translation()){}
Intersection::Intersection(Json::Value intrs):scaling(Scaling(intrs["scaling"])), translation(Translation(intrs["translation"])){}

//Halfspace

HalfSpace::HalfSpace():position(Point()), normal(Vector()), index(0), color(Color()){}
HalfSpace::HalfSpace(Json::Value hs):index(hs["index"].asInt()), color(Color(hs["color"])){
    for (unsigned int i = 0; i < 3 && i < hs["position"].size(); ++i){
        position.coordinates[i] = hs["position"][i].isDouble();
    }
    for (unsigned int i = 0; i < 3 && i < hs["normal"].size(); ++i){
        normal.coordinates[i] = hs["normal"][i].isDouble();
    }
}

//Sphere

Sphere::Sphere():radius(1.0), position(Point()), index(0), color(Color()){}
Sphere::Sphere(Json::Value sph):radius(sph["radius"].asDouble()), index(sph["index"].asInt()), color(Color(sph["color"])){
    //assert(sph.isMember("position") && sph["position"].isArray() && sph["position"].size() == 3);
    position = Point(sph["position"][0].asDouble(),
                    sph["position"][1].asDouble(),
                    sph["position"][2].asDouble());
}

bool Sphere::intersect(const Point& s, const Vector& d, Point& intersection) const {
    // Calculate the vector from the ray origin to the sphere's center
    Vector sc = getVec(s, position);

    // Calculate the dot products needed for the quadratic equation
    double d_sc = d.scalar(sc);
    double sc_ns = sc.scalar(sc);

    // Calculate the discriminant of the quadratic equation
    double discrim = radius * radius + d_sc * d_sc - sc_ns;

    // Check for intersection
    if (discrim < 0) {
        return false;
    } else {
        // Calculate the two possible intersection points
        double sqrt_discrim = sqrt(discrim);
        double t1 = d_sc + sqrt_discrim;
        double t2 = d_sc - sqrt_discrim;

        // Select the closest positive intersection
        double t = (t1 > 0 && t2 > 0) ? std::min(t1, t2) : std::max(t1, t2);
        if (t > 0) {
            // Calculate the intersection point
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
    //Color colorAtInter = hitObject->getColorAtInter(intersection, viewDir, lightSources, ambientLight);
    //Ambient
    resultColor = color.calculateAmbient(ambientLight);

    // cout << "Color: " << resultColor.ambient[0] << ", " << resultColor.ambient[1] << ", " << resultColor.ambient[2] << endl;

    //Normal at intersection point
    Vector normal = getVec(intersection, position).unit();

    //view direction (from intersection point to the viewer)
    Vector v = viewDir.unit();

    //Iterate over light sources
    for (const auto& light:lightSources){
        Vector l = getVec(intersection, light.position).unit(); //Light direction from intersection point to light source

        Vector r = (normal * (2 * normal.scalar(l)) - l).unit(); //reflection direction

        Color diffComp = color.calculateDiffuse(Color(light.intensity), l, normal);//diffuse component
        // cout << "Color diffuse: " << resultColor.diffuse[0] << ", " << resultColor.diffuse[1] << ", " << resultColor.diffuse[2] << endl;
        for(int i = 0; i < 3; ++i){
            resultColor.diffuse[i] += diffComp.diffuse[i];
        }

        Color specComp = color.calculateSpecular(Color(light.intensity), r, v);//Specular component
        for(int i = 0; i < 3; ++i){
            resultColor.specular[i] += specComp.specular[i];
        }
    }

    // cout << "Color: " << resultColor.ambient[0] << ", " << resultColor.ambient[1] << ", " << resultColor.ambient[2] << endl;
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