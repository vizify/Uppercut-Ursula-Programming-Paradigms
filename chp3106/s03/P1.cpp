#include <iostream>
using std::cout, std::endl;

class Pikachu {
public:
    virtual void salute() {         //must be virtual to be overridable
        cout << "Pikaaaa" << endl;
    }
};

class Raichu: public Pikachu {
public:
    void salute() {
        cout << "Raichuuuu" << endl;
    }
};

void meeting(Pikachu& p1, Pikachu& p2) {    //pass by reference to avoid object slicing
    p1.salute(); p2.salute();
}

int main() {
    Pikachu pika;
    Raichu rai;
    meeting(pika, rai);
}