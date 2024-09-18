#include "screen.hpp" //compile using: g++ main.cpp source.cpp constructors.cpp -o test.exe `pkg-config --cflags --libs opencv4` -ljsoncpp
using std::cout, std::endl;

int main(int argc, const char** argv) {
    // Open the JSON file
    std::ifstream file("input.json", std::ifstream::binary);

    // Parse the JSON data
    Json::Value root; //"root" is used to hold the whole json data after parsing
    file >> root;

    // Json::StreamWriterBuilder write;
    // std::string output = Json::writeString(write,root);

    // cout << output << endl;

    // Screen data
    Screen screen(root);

    // Medium data
    Medium medium(root);

    // Sources data
    Source source(root["sources"]);

    Color ambientLight(root["object"]["union"]["scaling"]["subject"]["sphere"]["color"]);

    Sphere sphere(root["objects"]["union"]["scaling"]["subject"]["sphere"]);

    file.close();
    Point rayOrigin = screen.observer;

    Point intersection;
    Vector rayDir = getRayDir(screen.observer, screen.position);
    if(sphere.intersect(rayOrigin, rayDir, intersection)){
        Vector viewDir = getViewDirection(intersection, rayOrigin);

        Color colorAtIntersection = sphere.getColorAtInter(intersection, viewDir, {source}, ambientLight);
        cout << "Color at intersection: " << colorAtIntersection.diffuse[0] << ", " << colorAtIntersection.diffuse[1] << ", " << colorAtIntersection.diffuse[2] << endl;
    }
    return 0;
}