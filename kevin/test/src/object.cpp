#include "object.hpp"

//Object

Object::~Object(){}

//Point

Point::Point(): coordinates{0, 0, 0, 1}{}
Point::Point(double x, double y, double z): coordinates{x, y, z, 1.0f}{}

//Vector

Vector::Vector(): coordinates(4, 0){}
Vector::Vector(double a, double b, double c): coordinates{a, b, c, 0}{}

//Intersection

Intersection::Intersection():scaling(Scaling()), translation(Translation()){}
Intersection::Intersection(Json::Value intrs):scaling(Scaling(intrs["scaling"])), translation(Translation(intrs["translation"])){}

//Halfspace

HalfSpace::HalfSpace():position(Point()), normal(Vector()), color(Color()), index(0){}
HalfSpace::HalfSpace(Json::Value hs):color(Color(hs["color"])), index(hs["index"].asInt()){
    for (unsigned int i = 0; i < 3 && i < hs["position"].size(); ++i){
        position.coordinates[i] = hs["position"][i].isDouble();
    }
    for (unsigned int i = 0; i < 3 && i < hs["normal"].size(); ++i){
        normal.coordinates[i] = hs["normal"][i].isDouble();
    }
}

//Sphere

Sphere::Sphere():radius(1.0), color(Color()), index(0), position(Point()){}
Sphere::Sphere(Json::Value sph):radius(sph["radius"].asDouble()), index(sph["index"].asInt()), color(Color(sph["color"])){
    assert(sph.isMember("position") && sph["position"].isArray() && sph["position"].size() == 3);
    position = Point(sph["position"][0].asDouble(),
                    sph["position"][1].asDouble(),
                    sph["position"][2].asDouble());
}

//Source

Source::Source():position(Point()), intensity(3,0){}
Source::Source(Json::Value src){
    for (unsigned int i = 0; i < 3 && i < src["position"].size(); ++i){
        position.coordinates[i] = src["position"][i].asDouble();
    }
    for (const auto& inten : src["intensity"]){
        intensity.push_back(inten.asInt());
    }
}

//Color

Color::Color():ambient(3, 0), diffuse(3, 0), specular(3, 0), reflected(3, 0), refracted(3, 0), shininess(1){}
Color::Color(Json::Value clr):shininess(clr["shininess"].asInt()){
    for (const auto& amb : clr["ambient"]){
        ambient.push_back(amb.asInt());
    }
    for (const auto& dif : clr["diffuse"]){
        diffuse.push_back(dif.asInt());
    }
    for (const auto& spec : clr["specular"]){
        specular.push_back(spec.asInt());
    }
    for (const auto&refl : clr["reflected"]){
        reflected.push_back(refl.asInt());
    }
    for (const auto&refr : clr["refracted"]){
        refracted.push_back(refr.asInt());
    }
}
Color::Color(const vector<double>& intensity){
    for(double value : intensity){
        ambient.push_back(static_cast<int>(value * 255));
        diffuse.push_back(static_cast<int>(value * 255));
        specular.push_back(static_cast<int>(value * 255));
    }
}

bool Sphere::intersect(const Point& s, const Vector& d, Point& intersection) const {
    Vector sc = getVec(s, position);
    //cout << "got position" << endl;
    double d_sc = d.scalar(sc);
    double sc_ns = sc.scalar(sc);
    double discrim = radius * radius + d_sc * d_sc - sc_ns;
    cout << discrim << endl;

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