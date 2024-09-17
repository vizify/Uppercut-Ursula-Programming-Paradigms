#include "header.hpp" //compile using: g++ main.cpp source.cpp -o test.exe `pkg-config --cflags --libs opencv4` -ljsoncpp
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
    Screen screen;
    screen.dpi = root["screen"]["dpi"].asInt();
    for (const auto& dim : root["screen"]["dimensions"]) {
        screen.dimensions.push_back(dim.asInt());
    }
    for (const auto& pos : root["screen"]["position"]) {
        screen.position.push_back(pos.asInt());
    }
    for (const auto& obs : root["screen"]["observer"]) {
        screen.observer.push_back(obs.asInt());
    }

    // Medium data
    Medium medium;
    for (const auto& amb : root["medium"]["ambient"]) {
        medium.ambient.push_back(amb.asFloat());
    }
    medium.index = root["medium"]["index"].asInt();
    medium.recursion = root["medium"]["recursion"].asInt();

    // Sources data
    std::vector<Source> sources;
    for (const auto& src : root["sources"]) {
        Source source;
        for (const auto& pos : src["position"]) {
            source.position.push_back(pos.asInt());
        }
        for (const auto& intensity : src["intensity"]) {
            source.intensity.push_back(intensity.asInt());
        }
        sources.push_back(source);
    }

    file.close();

    cout << "Screen DPI: " << screen.dpi << endl;
    cout << "Screen Dimensions: " << screen.dimensions[0] << "x" << screen.dimensions[1] << endl;
    cout << "Medium Ambient: " << medium.ambient[0] << ", " << medium.ambient[1] << ", " << medium.ambient[2] << endl;
    cout << "First Source Position: " << sources[0].position[0] << ", " << sources[0].position[1] << ", " << sources[0].position[2] << endl;

    return 0;
}