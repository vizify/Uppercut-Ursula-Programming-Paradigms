#include "source.hpp"

Source::Source():position(Point()), intensity(3,0){}
Source::Source(Json::Value src){
    for (unsigned int i = 0; i < 3 && i < src["position"].size(); ++i){
        position.coordinates[i] = src["position"][i].asDouble();
    }
    for (const auto& inten : src["intensity"]){
        intensity.push_back(inten.asDouble());
    }
}