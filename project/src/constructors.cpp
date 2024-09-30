// #include <opencv2/highgui/highgui.hpp>
// #include <cassert>

// #include "screen.hpp"
// #include "pointvec.hpp"
// #include "ray.hpp"
// #include "object.hpp"
// #include "source.hpp"
// #include "nonmem.hpp"

// using std::cout, std::endl;

// // //Object

// // Object::~Object(){}

// // Object::~Object(){}

// // //Screen

// // Screen::Screen():dpi(60),dimensions(2,1), position(Point()), observer(Point()){}
// // Screen::Screen(Json::Value root):dpi(root["screen"]["dpi"].asInt()){
// //     observer = Point(root["screen"]["observer"][0].asDouble(),
// //                     root["screen"]["observer"][1].asDouble(),
// //                     root["screen"]["observer"][2].asDouble());
// //     position = Point(root["screen"]["position"][0].asDouble(),
// //                     root["screen"]["position"][1].asDouble(),
// //                     root["screen"]["position"][2].asDouble());
// //     for (const auto& dim : root["screen"]["dimensions"]){
// //         dimensions.push_back(dim.asInt());
// //     }

// //     initPix();
// // }

// // //Pixel

// // Pixel::Pixel() : position(Point()), color(Color()){}
// // Pixel::Pixel(Screen scr, Color col, int dpi) : color(col){
// //         position.coordinates[0] = scr.position.coordinates[0] + scr.dimensions[0] / dpi;
// //         position.coordinates[1] = scr.position.coordinates[1] + scr.dimensions[1] / dpi;
// //         position.coordinates[2] = scr.position.coordinates[2];
// // }

// //Medium

// // Medium::Medium():ambient(Color()), index(0), recursion(0){}
// // Medium::Medium(Json::Value root):index(root["medium"]["index"].asInt()), recursion(root["medium"]["recursion"].asInt()){
// //     for(unsigned int i = 0; i < 3 && i < root["medium"]["ambient"].size(); ++i){
// //         ambient.ambient[i] = root["medium"]["ambient"][i].asDouble();
// //     }
// // }

// // //Source

// // Source::Source():position(Point()), intensity(3,0){}
// // Source::Source(Json::Value src){
// //     for (unsigned int i = 0; i < 3 && i < src["position"].size(); ++i){
// //         position.coordinates[i] = src["position"][i].asDouble();
// //     }
// //     for (const auto& inten : src["intensity"]){
// //         intensity.push_back(inten.asInt());
// //     }
// // }

// // //Point

// // Point::Point(): coordinates{0, 0, 0, 1}{}
// // Point::Point(double x, double y, double z): coordinates{x, y, z, 1.0f}{}

// // //Vector

// // Vector::Vector(): coordinates(4, 0){}
// // Vector::Vector(double a, double b, double c): coordinates{a, b, c, 0}{}

// // //Color

// // Color::Color():ambient(3, 0), diffuse(3, 0), specular(3, 0), reflected(3, 0), refracted(3, 0), shininess(1){}
// // Color::Color(Json::Value clr):shininess(clr["shininess"].asInt()){
// //     for (const auto& amb : clr["ambient"]){
// //         ambient.push_back(amb.asInt());
// //     }
// //     for (const auto& dif : clr["diffuse"]){
// //         diffuse.push_back(dif.asInt());
// //     }
// //     for (const auto& spec : clr["specular"]){
// //         specular.push_back(spec.asInt());
// //     }
// //     for (const auto&refl : clr["reflected"]){
// //         reflected.push_back(refl.asInt());
// //     }
// //     for (const auto&refr : clr["refracted"]){
// //         refracted.push_back(refr.asInt());
// //     }
// // }
// // Color::Color(const vector<double>& intensity){
// //     for(double value : intensity){
// //         ambient.push_back(static_cast<int>(value * 255));
// //         diffuse.push_back(static_cast<int>(value * 255));
// //         specular.push_back(static_cast<int>(value * 255));
// //     }
// // }

// // //Sphere

// // Sphere::Sphere():radius(1.0), color(Color()), index(0), position(Point()){}
// // Sphere::Sphere(Json::Value sph):radius(sph["radius"].asDouble()), index(sph["index"].asInt()), color(Color(sph["color"])){
// //     assert(sph.isMember("position") && sph["position"].isArray() && sph["position"].size() == 3);
// //     position = Point(sph["position"][0].asDouble(),
// //                     sph["position"][1].asDouble(),
// //                     sph["position"][2].asDouble());
// // }

// //Scaling

// Scaling::Scaling():factors(3, 0), subject(Sphere()){assert(factors.size() == 3);}
// Scaling::Scaling(Json::Value scl):subject(Sphere(scl["sphere"])){
//     assert(scl.isMember("factors") && scl["factors"].isArray());
//     for(const auto& fact : scl["factors"]){
//         factors.push_back(fact.asInt());
//     }
//     assert(factors.size() == scl["factors"].size());
// }

// // //Halfspace

// // HalfSpace::HalfSpace():position(Point()), normal(Vector()), color(Color()), index(0){}
// // HalfSpace::HalfSpace(Json::Value hs):color(Color(hs["color"])), index(hs["index"].asInt()){
// //     for (unsigned int i = 0; i < 3 && i < hs["position"].size(); ++i){
// //         position.coordinates[i] = hs["position"][i].isDouble();
// //     }
// //     for (unsigned int i = 0; i < 3 && i < hs["normal"].size(); ++i){
// //         normal.coordinates[i] = hs["normal"][i].isDouble();
// //     }
// // }

// //Translation

// Translation::Translation():factors(3, 0), subject(HalfSpace()){}
// Translation::Translation(Json::Value trnsl):subject(HalfSpace(trnsl["halfSpace"])){
//     for (const auto& fact : trnsl["factors"]){
//         factors.push_back(fact.asDouble());
//     }
// }


// //Rotation

// Rotation::Rotation():angle(45), direction(Vector()), subject(Sphere()){}
// Rotation::Rotation(Json::Value rot):angle(rot["angle"].asDouble()), subject(Sphere(rot["sphere"])){
//     for(unsigned int i = 0; i < 3 && i < rot["direction"].size(); ++i){
//         direction.coordinates[i] = rot["direction"][i].isDouble();
//     }
// }

// //Union

// Union::Union():scaling(Scaling()), translation(Translation()){}
// Union::Union(Json::Value un):scaling(Scaling(un["scaling"])), translation(Translation(un["translation"])){}

// // //Intersection

// // Intersection::Intersection():scaling(Scaling()), translation(Translation()){}
// // Intersection::Intersection(Json::Value intrs):scaling(Scaling(intrs["scaling"])), translation(Translation(intrs["translation"])){}

// //Difference

// Difference::Difference():scaling(Scaling()), translation(Translation()){}
// Difference::Difference(Json::Value diff):scaling(Scaling(diff["scaling"])), translation(Translation(diff["translation"])){}

// //Ray

// // Ray::Ray():origin(Point()), direction(getVec(Point(), origin).unit()){}
// // Ray::Ray(const Point& origin, const Vector& direction):origin(origin), direction(direction.unit()){}