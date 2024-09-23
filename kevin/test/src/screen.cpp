#include "screen.hpp"

//Point

Point::Point(): coordinates{0, 0, 0, 1}{}
Point::Point(double x, double y, double z): coordinates{x, y, z, 1.0f}{}

//Vector

Vector::Vector(): coordinates(4, 0){}
Vector::Vector(double a, double b, double c): coordinates{a, b, c, 0}{}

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

//Pixel

Pixel::Pixel() : position(Point()), color(Color()){}
Pixel::Pixel(Screen scr, Color col, int dpi) : color(col){
        position.coordinates[0] = scr.position.coordinates[0] + scr.dimensions[0] / dpi;
        position.coordinates[1] = scr.position.coordinates[1] + scr.dimensions[1] / dpi;
        position.coordinates[2] = scr.position.coordinates[2];
}

void Screen::initPix(){
    int width = dimensions[0] * dpi;
    int height = dimensions[1] * dpi;
    pixels = vector<vector<Pixel>>(height, vector<Pixel>(width, Pixel(*this, Color(), dpi)));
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