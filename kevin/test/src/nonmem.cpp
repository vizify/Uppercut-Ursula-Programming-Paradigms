#include <limits>
#include <vector>
#include <cassert>

#include "nonmem.hpp"
#include "pointvec.hpp"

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

//Point

Point::Point(): coordinates{0, 0, 0, 1}{}
Point::Point(double x, double y, double z): coordinates{x, y, z, 1.0f}{}

//Vector

Vector::Vector(): coordinates(4, 0){}
Vector::Vector(double a, double b, double c): coordinates{a, b, c, 0}{}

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
    return hitObject->getColorAtInter(intersection, viewDir, lightSources, ambientLight);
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