#include <string>
#include <vector>
#include <iostream>
using std::string, std::vector, std::cout, std::endl, std::cin;

class Wizard {
    string name;    // name of the wizard
    int hitPoints;  // number of hitPoints (HP), wizard is alive when HP > 0

public:
    Wizard(string name): name(name), hitPoints(23) {}
    void print() const {
        cout << name << " (" << this->hitPoints << " HP)" << endl;
    }
    bool isAlive() const {
        return this->hitPoints > 0;
    }
    void fireball(Wizard &w) {
        if (!w.isAlive() | !this->isAlive()) {
            return;
        }
        w.hitPoints -= 6;
    }
    void drain(Wizard &w) {
        if (!w.isAlive() | !this->isAlive()) {
            return;
        }
        w.hitPoints -= 3;
        this->hitPoints += 2;
    }
};

int main() {
    Wizard w1("medivh"); Wizard w2("gul'dan");

    cout << "Fight begin :" << endl;
    w1.print(); w2.print();
    cout << endl;

    string input;
    while (true) {
        std::getline(cin, input);
        if (input == "fireball") {
            w1.fireball(w2);
        } else if ( input == "drain" ) {
            w1.drain(w2);
        } else { break; }
        std::swap(w1, w2);  // swap wizard's positions so the other can attack
    }
    cout << "End of fight :" << endl;
    w1.print(); w2.print();
}


