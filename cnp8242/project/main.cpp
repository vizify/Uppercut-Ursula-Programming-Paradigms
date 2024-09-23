#include "screen.hpp" //compile using: g++ main.cpp source.cpp constructors.cpp -o test.exe `pkg-config --cflags --libs opencv4` -ljsoncpp
using std::cout, std::endl;

int main(int argc, const char** argv) {
    // Open the JSON file
    std::ifstream file("input.json", std::ifstream::binary);

    // Parse the JSON data
    Json::Value root; //"root" is used to hold the whole json data after parsing
    file >> root;

        // Check if required keys exist
    if (!root.isMember("screen") || !root["screen"].isMember("observer") || !root["screen"].isMember("position")) {
        std::cerr << "Missing screen data" << std::endl;
        return 1;
    }
    if (!root.isMember("medium") || !root["medium"].isMember("ambient")) {
        std::cerr << "Missing medium data" << std::endl;
        return 1;
    }
    if (!root.isMember("sources") || root["sources"].empty()) {
        std::cerr << "Missing sources data" << std::endl;
        return 1;
    }
    if (!root.isMember("objects") || root["objects"].empty()) {
        std::cerr << "Missing objects data" << std::endl;
        return 1;
    }

    // Screen data
    std::cout << "Parsing screen data..." << std::endl;
    Screen screen(root);
    std::cout << "Screen data parsed successfully." << std::endl;

    // Medium data
    std::cout << "Parsing medium data..." << std::endl;
    Medium medium(root);
    std::cout << "Medium data parsed successfully." << std::endl;

    // Sources data
    std::cout << "Parsing sources data..." << std::endl;
    Source source(root);
    std::cout << "Sources data parsed successfully." << std::endl;

    std::cout << "Parsing objects data..." << std::endl;
    Color ambientLight(root["object"][0]["union"][0]["scaling"]["subject"]["sphere"]["color"]);

    Sphere sphere(root["objects"][0]["union"][0]["scaling"]["subject"]["sphere"]);
    std::cout << "Objects data parsed successfully." << std::endl;

    file.close();
    Point rayOrigin = screen.observer;

    Point intersection;
    cout << "rayOrigin: " << rayOrigin << endl;
    Vector rayDir = getRayDir(screen.observer, screen.position);
    cout << "rayDir: " << rayDir << endl;

    if(sphere.intersect(rayOrigin, rayDir, intersection)){
        Vector viewDir = getViewDirection(intersection, rayOrigin);

        Color colorAtIntersection = sphere.getColorAtInter(intersection, viewDir, {source}, ambientLight);
        cout << "Color at intersection: " << colorAtIntersection.diffuse[0] << ", " << colorAtIntersection.diffuse[1] << ", " << colorAtIntersection.diffuse[2] << endl;
    }
    return 0;
}