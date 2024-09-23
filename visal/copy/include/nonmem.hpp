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

Vector getVec(const Point& a, const Point& b);

Vector getViewDirection(const Point& intersection, const Point& rayOrigin);

Vector getRayDir(const Point& observer, const Point& screenPosition);

void renderScene(Screen& screen, const vector<Object*>& objects, const vector<Source>& lightSources, const Color& ambientLight);

Point calculatePixPos(const Screen& screen, int x, int y);

Color traceRay(Ray ray, const vector<Object*>& objects, const vector<Source>& lightSources, const Color& ambientLight);

#endif