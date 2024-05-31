/*# S04-P1

Why do we get a runtime error with this code ? Correct the `searchFor` function **only**, such that it produces the expected result (`grrrrrr`).

> :warning: Careful !! This code may compile and run as expected (depending on your system), but there is still a (HUGE) problem in it !

```cpp*/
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

Pokemon* searchFor(const string& name) {
    static Fukano fuka;
    static Nebulak nebu;
    Pokemon* p = nullptr;
    if (name == "Fukano") {
        p = &fuka;
    } else if (name == "Nebulak") {
        p = &nebu;
    }
    return p;
}


int main() {
    Pokemon* p = searchFor("Fukano");
    p->speak();
}
//```

