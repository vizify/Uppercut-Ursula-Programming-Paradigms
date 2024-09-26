#ifndef SOURCE_HPP
#define SOURCE_HPP

#include <vector>
#include <algorithm>

#include "pointvec.hpp"
#include "screen.hpp"
#include "color.hpp"

using std::vector;

struct Source{
    Point position;
    vector<double> intensity;

    Source();
    Source(Json::Value src);
};

struct Medium{
    Color ambient;
    int index;
    int recursion;

    Medium();
    Medium(Json::Value root);
};

#endif