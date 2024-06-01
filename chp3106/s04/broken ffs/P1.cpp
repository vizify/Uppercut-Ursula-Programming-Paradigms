#include <iostream>
#include <string>
using std::cout, std::endl, std::string;

class Pokemon {
public:
    virtual void speak() const = 0;
};
struct Fukano: public Pokemon {
    void speak() const {
        cout << "grrrrrr" << endl;
    }
};
struct Nebulak: public Pokemon {
    void speak() const {
        cout << "woooooo" << endl;
    }
};

Pokemon* searchFor(const string& name) {    //add "new"
    Fukano fuka;
    Nebulak nebu;
    Pokemon* p = nullptr;
    if (name == "Fukano") {
        p = new Fukano(fuka);
    } else if (name == "Nebulak") {
        p = new Nebulak(nebu);
    }
    return p;
}

int main() {
    Pokemon* p = searchFor("Fukano");
    p->speak();
}