#ifndef HEADER_HPP
#define HEADER_HPP

#include <vector>
#include <jsoncpp/json/json.h>
#include <cmath>

#include "pointvec.hpp"
#include "nonmem.hpp"
#include "source.hpp"
#include "object.hpp"
#include "ray.hpp"

using std::vector;

struct Pixel{
    Point position;
    Color color;

    Pixel();
    Pixel(Screen scr, Color col = Color(), int dpi = 1);
};

struct Screen{
    int dpi;
    vector<int> dimensions;
    Point position;
    Point observer;
    vector<vector<Pixel>> pixels; //2D vector of pixels (representing a 2D screen)

    Screen();
    Screen(Json::Value root);

    void initPix();
    void setPixCol(int x, int y, const Color& color);
    Color getPixCol(int x, int y) const;
};


#endif