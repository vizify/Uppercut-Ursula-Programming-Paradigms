/*# S04-P2

What is the problem with the following code ?  Correct the `searchFor` function **only**, such that it produces the expected result (`grrrrrr`).

```cpp*/
#include <iostream>
#include <string>
#include <memory>
using std::cout, std::endl, std::string, std::unique_ptr;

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

unique_ptr<Pokemon> searchFor(const string& name) {
    if (name == "Fukano") {
        return unique_ptr<Pokemon>(new Fukano);
    } else if (name == "Nebulak") {
        return unique_ptr<Pokemon>(new Nebulak);
    }
    return nullptr;
}

int main() {
    unique_ptr<Pokemon> p = searchFor("Fukano");
    p->speak();
}
//```

