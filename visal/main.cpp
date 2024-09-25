#include <iostream>
#include <fstream>
#include <jsoncpp/json/json.h>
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


    // Color ambientLight(root["objects"][0]["union"][0]["scaling"]["subject"]["sphere"]["color"]);
    // cout << "Ambient: " << ambientLight.ambient[0] << ", " << ambientLight.ambient[1] << ", " << ambientLight.ambient[2] << endl;

    vector<Object*> objects;
    vector<Color> ambientLight;
    for (const auto& object : root["objects"]) {
        for (const auto& unionObj : object["union"]) {
            //parsing all 
            if (unionObj.isMember("scaling")) { //checks if the object has a member "scaling"
                const auto& subject = unionObj["scaling"]["subject"];
                if (subject.isMember("sphere")) {   //checks if the object has the member "sphere"
                    ambientLight.push_back(Color(unionObj["scaling"]["subject"]["sphere"]["color"]));
                    objects.push_back(new Sphere(subject["sphere"]));
                    Sphere* sphPtr = dynamic_cast<Sphere*>(objects.back());
                    if (sphPtr) {
                        cout << "Radius: " << sphPtr->radius << endl;
                    }
                }
            }
            // else if(unionObj.isMember("scaling") && unionObj["scaling"].isMember("alt_subject")){   //checks if the object has the member "alt_subject" inside the "scaling" member
            //     const auto& altSubject = unionObj["scaling"]["alt_subject"];
            //     if(altSubject.isMember("sphere")){ //checks if the object has the member "sphere"
            //         altAmbientLight.push_back(Color(altSubject["sphere"]["color"]));
            //         altObjects.push_back(new Sphere(altSubject["sphere"]));
            //         Sphere* altSphPtr = dynamic_cast<Sphere*>(altObjects.back());
            //         if(altSphPtr){
            //             cout << "Radius: " << altSphPtr->radius << endl;
            //         }
            //     }
            // }
        }
    }
    cout << "Objects data parsed successfully." << endl;

    file.close();
    try{
        vector<vector<Ray*>> rays;

        rays.resize(screen.dimensions[1] * screen.dpi);
        for (int i = 0; i < screen.dimensions[1] * screen.dpi; ++i){
            rays[i].resize(screen.dimensions[0] * screen.dpi, nullptr);
        }
        // cout << rays.size() << endl;
        // cout << rays[0].size() << endl;

        //Create an OpenCV matrix to store the image

        cv::Mat image(screen.dimensions[1] * screen.dpi, screen.dimensions[0] * screen.dpi, CV_8UC3, cv::Scalar(0, 0, 0));

        for(size_t i = 0; i < rays.size(); ++i){
            for(size_t j = 0; j < rays[i].size(); ++j){
                rays[i][j] = new Ray(screen.observer, getRayDir(screen.observer, screen.pixels[i][j].position));
            }
        }


        for(size_t i = 0; i < rays.size(); ++i){
            for(size_t j = 0; j < rays[i].size(); ++j){
                Point intersection;
                Object* closestObject = nullptr;
                double closestT = std::numeric_limits<double>::max();

                for (Object* obj : objects) {  // Iterate over all objects
                    Point tempIntersection;
                    if (obj->intersect(rays[i][j]->origin, rays[i][j]->direction, tempIntersection)) {
                        // Compute t value to check the closest intersection
                        double t = (tempIntersection.coordinates[0] - rays[i][j]->origin.coordinates[0]) / rays[i][j]->direction.coordinates[0];
                        if (t < closestT) {
                            closestT = t;
                            intersection = tempIntersection;
                            closestObject = obj;
                        }
                        // if(i <= 12 && j == 4){
                        //     cout << i << j << "intersected" << endl;
                        // }
                    }
                }
                // cout << "ray " << i+1 << ", " << j+1 << ": " << rays[i][j]->direction << endl;
                // cout << "pixel coordinates " << i+1 << ", " << j+1 << ": " << screen.pixels[i][j].position << endl;
                
                if(closestObject){
                    Vector viewDir = getViewDirection(intersection, rays[i][j]->origin);
                    // cout << "pixel coordinates " << i+1 << ", " << j+1 << ": " << screen.pixels[i][j].position << endl;
                    // cout << "viewDir: "<< viewDir << endl;
                    Color colorAtIntersection = traceRay(*rays[i][j], objects, sources, ambientLight[0]);
                    // Color colorAtIntersection = objects[0]->getColorAtInter(intersection, viewDir, sources, ambientLight);
                    // cout << "Color at intersection: " << colorAtIntersection.diffuse[0] << ", " << colorAtIntersection.diffuse[1] << ", " << colorAtIntersection.diffuse[2] << endl;

                    //update image with the calculated color
                    image.at<cv::Vec3b>(i, j) = cv::Vec3b(
                        static_cast<unsigned char>(std::min(255, static_cast<int>(colorAtIntersection.diffuse[0] + colorAtIntersection.specular[0] + colorAtIntersection.ambient[0]))),
                        static_cast<unsigned char>(std::min(255, static_cast<int>(colorAtIntersection.diffuse[1] + colorAtIntersection.specular[1] + colorAtIntersection.ambient[1]))),
                        static_cast<unsigned char>(std::min(255, static_cast<int>(colorAtIntersection.diffuse[0] + colorAtIntersection.specular[0] + colorAtIntersection.ambient[0])))
                    );
                    // cout << "Imaged saved" << endl;
                }
            }
        }

        // Save the image as a PNG file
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

        // for (auto& object : altObjects) {
        //     delete object;  // Clean up altObjects
        // }
    }catch(std::runtime_error& e){cout << e.what() << endl;};

    cout << "Program terminated normally" << endl;
    return 0;
}