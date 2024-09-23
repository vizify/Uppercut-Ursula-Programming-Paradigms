#include <iostream>
#include <fstream>
#include <jsoncpp/json/json.h>
#include "screen.hpp"
#include "pointvec.hpp"
#include "ray.hpp"
#include "object.hpp"
#include "source.hpp"
#include "nonmem.hpp"
#include <vector>
#include <limits>

using std::cout, std::endl, std::vector;

int main(int argc, const char** argv) {
    // Open the JSON file
    std::ifstream file("input.json", std::ifstream::binary);

    // Parse the JSON data
    Json::Value root; //"root" is used to hold the whole json data after parsing
    file >> root;

        // Check if required keys exist
    if (!root.isMember("screen") || !root["screen"].isMember("observer") || !root["screen"].isMember("position")) {
        std::cerr << "Missing screen data" << endl;
        return 1;
    }
    if (!root.isMember("medium") || !root["medium"].isMember("ambient")) {
        std::cerr << "Missing medium data" << endl;
        return 1;
    }
    if (!root.isMember("sources") || root["sources"].empty()) {
        std::cerr << "Missing sources data" << endl;
        return 1;
    }
    if (!root.isMember("objects") || root["objects"].empty()) {
        std::cerr << "Missing objects data" << endl;
        return 1;
    }

    // Screen data
    cout << "Parsing screen data..." << endl;
    Screen screen(root);
    cout << "Screen data parsed successfully." << endl;

    // Medium data
    cout << "Parsing medium data..." << endl;
    Medium medium(root);
    cout << "Medium data parsed successfully." << endl;

    // Sources data
    cout << "Parsing sources data..." << endl;
    Source source(root);
    cout << "Sources data parsed successfully." << endl;
    //Object data
    cout << "Parsing objects data..." << endl;
    Color ambientLight(root["object"][0]["union"][0]["scaling"]["subject"]["sphere"]["color"]);

    Sphere sphere(root["objects"][0]["union"][0]["scaling"]["subject"]["sphere"]);
    cout << "Objects data parsed successfully." << endl;

    file.close();

    vector<vector<Ray*>> rays;

    rays.resize(screen.dimensions[1] * screen.dpi);
    for (size_t i = 0; i < screen.dimensions[1] * screen.dpi; ++i){
        rays[i].resize(screen.dimensions[0] * screen.dpi, nullptr);
    }
    cout << rays.size() << endl;
    cout << rays[0].size() << endl;

    for(size_t i = 0; i < rays.size(); ++i){
        for(size_t j = 0; j < rays[i].size(); ++j){
            rays[i][j] = new Ray(screen.observer, getRayDir(screen.observer, screen.pixels[i][j].position));
        }
    }


    for(size_t i = 0; i < rays.size(); ++i){
        for(size_t j = 0; j < rays[i].size(); ++j){
            Point intersection;
            if(sphere.intersect(rays[i][j]->origin, rays[i][j]->direction, intersection)){
                Vector viewDir = getViewDirection(intersection, rays[i][j]->origin);

                Color colorAtIntersection = sphere.getColorAtInter(intersection, viewDir, {source}, ambientLight);
                cout << "Color at intersection: " << colorAtIntersection.diffuse[0] << ", " << colorAtIntersection.diffuse[1] << ", " << colorAtIntersection.diffuse[2] << endl;
            }
        }
    }
    return 0;
}