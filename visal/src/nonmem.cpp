#include <limits>
#include <vector>
#include <cassert>
#include <iostream>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgcodecs.hpp>

#include "nonmem.hpp"

using std::cout, std::endl;

//Operator overloading

vector<double> operator *(const vector<double>& vec, const double& scalar){
    vector<double> res(vec.size());
    std::transform(vec.begin(), vec.end(), res.begin(), [scalar](double val){
        return val * scalar;
    });
    return res;
}

vector<double>& operator*=(vector<double>& vec, double scalar) {
    std::transform(vec.begin(), vec.end(), vec.begin(), [scalar](double& val) {
        return val * scalar;
    });
    return vec;
}

vector<double> operator*(const vector<double>& vec, const vector<double>& vec2) {
    vector<double> res(vec.size());
    for (size_t i = 0; i < vec.size() && i < vec2.size(); ++i) {
        res[i] = vec[i] * vec2[i];
    }
    return res;
}

vector<double>& operator*=(vector<double>& vec, const vector<double>& vec2) {
    vec = vec * vec2;
    return vec;
}

vector<double>& operator+=(std::vector<double>& lhs, const std::vector<double>& rhs) {
    if (lhs.size() != rhs.size()) {
        throw std::invalid_argument("Vectors must be of the same size");
    }

    for (size_t i = 0; i < lhs.size(); ++i) {
        lhs[i] += rhs[i];
    }

    return lhs;
}

//methods

Vector getVec(const Point& a, const Point& b){
    Point res = a;
    res -= b;
    return Vector(res.coordinates[0], res.coordinates[1], res.coordinates[2]);
}

Vector getViewDirection(const Point& intersection, const Point& rayOrigin){
    return getVec(intersection, rayOrigin).unit();
}

Vector getRayDir(const Point& observer, const Point& screenPosition){
    return getVec(observer, screenPosition).unit();
}

// void renderScene(Screen& screen, const vector<Object*>& mObjects,  const vector<Object*>& objects, const vector<Source>& lightSources, const Color& ambientLight){
//     int width = screen.dimensions[0] * screen.dpi;
//     int height = screen.dimensions[1] * screen.dpi;

//     //Create an OpenCV matrix to store the image
//     cv::Mat image(height, width, CV_8UC3, cv::Scalar(0, 0, 0));

//     //loop through every pixel
//     for(int y = 0; y < height; ++y){
//         for(int x = 0; x < width; ++x){
//             //calculate the pos of pixels in the screen
//             Point pixelPosition = calculatePixPos(screen, x, y);
//             //generate a ray through the pixel
//             Ray ray(screen.observer, getRayDir(screen.observer, pixelPosition));
//             //trace ray and set the color of the pixel
//             Color pixelColor = traceRay(ray, objects, lightSources, ambientLight);

//             // Update the image with the calculated color
//             image.at<cv::Vec3b>(y, x) = cv::Vec3b(
//                 static_cast<unsigned char>(pixelColor.diffuse[2]),
//                 static_cast<unsigned char>(pixelColor.diffuse[1]),
//                 static_cast<unsigned char>(pixelColor.diffuse[0])
//             );

//             //set color of pixel on the screen
//             // screen.setPixCol(x, y, pixelColor);
//         }
//     }
//     // Save the image as a PNG file
//     cv::imwrite("output.png", image);
// }

Point calculatePixPos(const Screen& screen, int x, int y){
    //Calculating the pixel dimensions
    double pixelWidth = 1.0 / screen.dpi;
    double pixelHeight = 1.0 / screen.dpi;
    //calculating the pixel positions (screenX and screenY are calculated by adding pixel's offset, scaled by its width and hight, to the screen's position)
    double screenX = screen.position.coordinates[0] + (x + 0.5) * pixelWidth;   //0.5 offset centers the pixel
    double screenY = screen.position.coordinates[1] + (y + 0.5) * pixelHeight;
    double screenZ = screen.position.coordinates[2];    //screenZ remained unchanged
    
    return Point(screenX, screenY, screenZ);
}

Color traceRay(Ray ray, const vector<Object*>& objects, const vector<Source>& lightSources, const Color& ambientLight){
    Point intersection;
    Object* hitObject = nullptr;
    double closestT = std::numeric_limits<double>::max();

    //find closest intersection
    for(const auto& object:objects){
        Point tempIntersection;
        if(object->intersect(ray.origin, ray.direction, tempIntersection)){
            double t = (tempIntersection.coordinates[0] - ray.origin.coordinates[0]) / ray.direction.coordinates[0];
            if(t < closestT){
                closestT = t;
                intersection = tempIntersection;
                hitObject = object;
            }
        }
    }

    //return def color of no hit
    if (!hitObject){
        return Color(); //defualt color (black)
    }

    //calculate view direction (from intersection point to viewer)
    Vector viewDir = getViewDirection(intersection, ray.origin);

    //initialize the color at the intersection with ambient contribution
    Color finalColor = hitObject->getColorAtInter(intersection, viewDir, lightSources, ambientLight);

    Sphere* sphere = dynamic_cast<Sphere*>(hitObject);
    
    if (sphere) {
        // Add ambient light contribution
        finalColor.ambient = sphere->color.calculateAmbient(ambientLight).ambient;
        // finalColor.diffuse += ambientLight.diffuse * sphere->color.ambient;

        //Iterate over light sources to add diffuse and specular components
        for (const auto& light : lightSources) {
            //calculate light direction
            Vector lightDir = getVec(intersection, light.position).unit();
            
            //shadow ray tracing
            if(isInShadow(intersection, light, objects, sphere)){
                for(int i = 0; i < 3; ++i){
                    finalColor.diffuse[i] *= 0.5; //half the intensity
                    finalColor.specular[i] *= 0.5;
                }
                continue; //skips to the next light source if this one is blocked
            }

            //calculate diffuse lighting (based on Lambert's cosine law)
            Color diffuseComp = sphere->color.calculateDiffuse(Color(light.intensity), lightDir, getVec(intersection, sphere->position).unit());
            for(int i = 0; i < 3; ++i){
                finalColor.diffuse[i] += diffuseComp.diffuse[i]; //Accumulate diffuse light contribution
            }

            //calculate specular lighting
            Vector reflectDir = (getVec(intersection, sphere->position).unit() * (2 * getVec(intersection, sphere->position).unit().scalar(lightDir)) - lightDir).unit();
            Color specularComp = sphere->color.calculateSpecular(Color(light.intensity), reflectDir, viewDir);
            for(int i = 0; i < 3; ++i){
                finalColor.specular[i] += specularComp.specular[i]; //Accumulate specular light contribution
            }
            //else{
            // cout << "intersection not in shadow" << endl;
            //}
        }
    }
    return finalColor;
}


bool isInShadow(const Point& intersection, const Source& light, const vector<Object*>& objects, const Object* hitObject) {
    Vector lightDir = getVec(intersection, light.position).unit();
    Point shadowRayOrigin = intersection + lightDir * 1e-4;
    Ray shadowRay(shadowRayOrigin, lightDir);

    for (const auto& object : objects) {
        Point shadowIntersection;
        if (object != hitObject && object->intersect(shadowRay.origin, shadowRay.direction, shadowIntersection)) {
            return true; //In shadow
        }
    }
    return false; //No object blocks the light source
}