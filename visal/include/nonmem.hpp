#ifndef GET_HPP
#define GET_HPP

#include <vector>

#include "pointvec.hpp"
#include "screen.hpp"
#include "object.hpp"
#include "source.hpp"
#include "ray.hpp"

using std::vector;

struct Screen;
struct Object;
struct Ray;

Vector getVec(const Point& a, const Point& b);

Vector getViewDirection(const Point& intersection, const Point& rayOrigin);

Vector getRayDir(const Point& observer, const Point& screenPosition);

void renderScene(Screen& screen, const vector<Object*>& objects, const vector<Source>& lightSources, const Color& ambientLight);

Point calculatePixPos(const Screen& screen, int x, int y);

Color traceRay(Ray ray, const vector<Object*>& objects, const vector<Source>& lightSources, const Color& ambientLight);

bool isInShadow(const Point& intersection, const Source& light, const vector<Object*>& objects, const Object* hitObject);

double colorComb(const double& one, const double& two);

bool calculateRefractDir(const Vector& incident, const Vector& normal, double n1, double n2, Vector& refracted);

#endif