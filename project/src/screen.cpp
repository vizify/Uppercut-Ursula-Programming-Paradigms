#include "screen.hpp"

//Screen

Screen::Screen():dpi(60),dimensions(2,1), position(Point()), observer(Point()){}
Screen::Screen(Json::Value root):dpi(root["screen"]["dpi"].asInt()){
    observer = Point(root["screen"]["observer"][0].asDouble(),
                    root["screen"]["observer"][1].asDouble(),
                    root["screen"]["observer"][2].asDouble());
    position = Point(root["screen"]["position"][0].asDouble(),
                    root["screen"]["position"][1].asDouble(),
                    root["screen"]["position"][2].asDouble());
    for (const auto& dim : root["screen"]["dimensions"]){
        dimensions.push_back(dim.asInt());
    }

    initPix();
}

//Pixel

Pixel::Pixel() : position(Point()), color(Color()){}
Pixel::Pixel(Screen scr, Color col, int dpi) : color(col), position(scr.position){}

//Medium

Medium::Medium():ambient(Color()), index(0), recursion(0){}
Medium::Medium(Json::Value root):index(root["medium"]["index"].asInt()), recursion(root["medium"]["recursion"].asInt()){
    for(unsigned int i = 0; i < 3 && i < root["medium"]["ambient"].size(); ++i){
        ambient.ambient[i] = root["medium"]["ambient"][i].asDouble();
    }
}

//Methods

void Screen::initPix(){
    double width = dimensions[0] * dpi;
    double height = dimensions[1] * dpi;
    pixels = vector<vector<Pixel>>(height, vector<Pixel>(width, Pixel(*this, Color(), dpi)));

    double pixelWidth = 1.0/dpi;
    double pixelHeight = 1.0/dpi;

    for(size_t i = 0; i < pixels.size(); ++i){
        for(size_t j = 0; j < pixels[i].size(); ++j){
            pixels[i][j].position.coordinates[0] += j * pixelWidth;
            pixels[i][j].position.coordinates[1] += i * pixelHeight;
        }
    }
}

void Screen::setPixCol(int x, int y, const Color& color){
    if (x >= 0 && x < dimensions[0]*dpi && y >= 0 && y < dimensions[1]*dpi){
        pixels[y][x].color = color;
    }
}

Color Screen::getPixCol(int x, int y) const{
    if(x >= 0 && x < dimensions[0]*dpi && y >= 0 && y < dimensions[1]*dpi){
        return pixels[y][x].color;
    }
    return Color(); //returns default color for out of bound
}