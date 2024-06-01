#pragma once
#include <algorithm>
#include <string>

using std::min, std::max, std::string, std::to_string;
class Stat {
    int base;
    int _current;
    bool limitToBase;
public:
    const int& current;
    Stat() : limitToBase(false), current(_current) {}
    Stat(bool limitToBase) : limitToBase(limitToBase), current (_current) {}
    void setBase(int value){
        this->base = this->_current = value;
        this->base = min(max(this->base, 0), 100);
    };
    void operator ++(){
        this->base += 2;
        this->base = min(max(this->base, 0), 100);
    }
    void reset(){
        this->_current = this->base;
    }

    void modify(int delta){
        this->_current += delta;
        if (limitToBase){
            this->_current = min(max(this->current, 0), this->base);
        }else{
            this->_current = min(max(this->_current, 0), 100);
        }
    }

    string toString() const{
        return to_string (this->_current) + "/" + to_string(this->base);
    }
};

