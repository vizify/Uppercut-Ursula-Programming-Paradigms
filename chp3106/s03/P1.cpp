#include <iostream>
using std::cout, std::endl;

class Pikachu {
public:
    virtual void salute() {
        cout << "Pikaaaa" << endl;
    }
};

class Raichu: public Pikachu {
public:
    void salute() {
        cout << "Raichuuuu" << endl;
    }
};

void meeting(Pikachu& p1, Pikachu& p2) {
    p1.salute(); p2.salute();
}

int main() {
    Pikachu pika;
    Raichu rai;
    meeting(pika, rai);
}