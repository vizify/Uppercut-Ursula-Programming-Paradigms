#ifndef HEADER_HPP
#define HEADER_HPP

#include <vector>
#include <jsoncpp/json/json.h>
//#include <json/json.h> //for MacOS
#include <cmath>
#include <ostream>

#include "pointvec.hpp"
#include "source.hpp"
#include "color.hpp"

using std::vector;

struct Screen;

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