#include <iostream>
#include <fstream>
#include <jsoncpp/json/json.h>
//#include <json/json.h> //for MacOS
#include <vector>
#include <limits>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgcodecs.hpp>

#include "pointvec.hpp"
#include "screen.hpp"
#include "ray.hpp"
#include "object.hpp"
#include "source.hpp"
#include "nonmem.hpp"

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
    //cout << "screen pos: " << screen.position << endl;
    cout << "Screen data parsed successfully." << endl;

    // Medium data
    cout << "Parsing medium data..." << endl;
    Medium medium(root);
    cout << "Medium data parsed successfully." << endl;

    // Sources data
    cout << "Parsing sources data..." << endl;
    vector<Source> sources;
    for(unsigned int i = 0; i < root["sources"].size(); ++i){
        sources.push_back(Source(root["sources"][i]));
    }
    cout << "Sources data parsed successfully." << endl;

    //Object data
    cout << "Parsing objects data..." << endl;

    vector<Object*> objects;
    vector<Color> ambientLight;
    for (const auto& object : root["objects"]) {
            //parsing all 
            Object* obj = parseObject(object);
            if(obj){
                objects.push_back(obj);
                if(Sphere* obj1 = dynamic_cast<Sphere*>(objects.back())){
                    ambientLight.push_back(obj1->color);
                    cout << obj1->radius << endl;
                }else if(HalfSpace* obj1 = dynamic_cast<HalfSpace*>(objects.back())){
                    ambientLight.push_back(obj1->color);
                    cout << obj1->normal << endl;
                }
            }
            cout << "Objects data parsed successfully." << endl;
        //     if(object.isMember("sphere")){
        //         const auto& subject = object["sphere"];
        //         ambientLight.push_back(Color(subject["color"]));
        //         objects.push_back(new Sphere(subject));
        //         Sphere* sphPtr = dynamic_cast<Sphere*>(objects.back());
        //         if (sphPtr) {
        //             cout << "Radius: " << sphPtr->radius << endl;
        //         }
        //     }
        //     else if(object.isMember("halfSpace")){
        //         const auto& subject = object["halfSpace"];
        //         ambientLight.push_back(Color(subject["color"]));
        //         objects.push_back(new HalfSpace(subject));
        //         HalfSpace* hsPtr = dynamic_cast<HalfSpace*>(objects.back());
        //         if(hsPtr){
        //             cout << "Ambient " <<  hsPtr->color.ambient[0] << ", " << hsPtr->color.ambient[1] << ", " << hsPtr->color.ambient[2] << endl;
        //         }
        //     }
        // }
    }

    cout << "Objects data parsed successfully." << endl;

    file.close();
    try{
        vector<vector<Ray*>> rays;

        rays.resize(screen.dimensions[1] * screen.dpi);
        for (int i = 0; i < screen.dimensions[1] * screen.dpi; ++i){
            rays[i].resize(screen.dimensions[0] * screen.dpi, nullptr);
        }
        //Create an OpenCV matrix to store the image

        cv::Mat image(screen.dimensions[1] * screen.dpi, screen.dimensions[0] * screen.dpi, CV_8UC3, cv::Scalar(0, 0, 0));

        for(size_t i = 0; i < rays.size(); ++i){
            for(size_t j = 0; j < rays[i].size(); ++j){
                rays[i][j] = new Ray(screen.observer, getRayDir(screen.observer, screen.pixels[i][j].position));
            }
        }


        for(size_t i = 0; i < rays.size(); ++i){
            for(size_t j = 0; j < rays[i].size(); ++j){
                Color colorAtIntersection = traceRay(*rays[i][j], objects, sources, ambientLight);
                image.at<cv::Vec3b>(i, j) = cv::Vec3b(
                    static_cast<unsigned char> (colorAtIntersection.ambient[2]),
                    static_cast<unsigned char> (colorAtIntersection.ambient[1]),
                    static_cast<unsigned char> (colorAtIntersection.ambient[0])
                );
                // cout << "Imaged saved" << endl;
            }
        }

        // Save the image in a PNG file
        cv::imwrite("output.png", image);
        
        // Clean up allocated memory
        for (auto& row : rays) {
            for (auto& ray : row) {
                delete ray;  // Clean up rays
            }
        }

        for (auto& object : objects) {
            delete object;  // Clean up objects
        }

    }catch(std::runtime_error& e){cout << e.what() << endl;}; // error handling;

    cout << "Program terminated normally" << endl;
    return 0;
}