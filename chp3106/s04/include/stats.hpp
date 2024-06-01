#pragma once

#include <string>

class Stat {
    int base;
    int current_;
    bool limitToBase;
public:
    const int& current; // read-only reference to current_
    Stat(): limitToBase(false), current(current_) {}
    Stat(bool limitToBase): limitToBase(limitToBase), current(current_) {}

    void setBase(int value) {
        this->base = value;
        this->current_ = value;
    }

    void operator++() {
        base += 2;
    }

    void reset() {
        current_ = base;
    }

    void modify(int delta) {
        current_ += delta;

        if (current_ < 0) {
            current_ = 0;
        }
        if (current_ > 100) {
            current_ = 100;
        }


        if (limitToBase == true) {
            if (current_ > base) {
                current_ = base;
            }
        }
    }

    std::string toString() const {
        return std::to_string(current_) + "/" + std::to_string(base);
    }
};

