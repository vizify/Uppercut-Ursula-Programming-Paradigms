#ifndef HEADER_HPP
#define HEADER_HPP

#include <iostream>
#include <fstream>
#include <vector>
#include <jsoncpp/json/json.h>
#include <cmath>
#include "pointvec.hpp"
#include "get.hpp"
#include "source.hpp"
#include "object.hpp"


using std::vector;

class Screen{
public:
    int dpi;
    vector<int> dimensions;
    Point position;
    Point observer;

    Screen();
    Screen(Json::Value root);
};

class Medium{
public:
    Color ambient;
    int index;
    int recursion;

    Medium();
    Medium(Json::Value root);
};


#endif