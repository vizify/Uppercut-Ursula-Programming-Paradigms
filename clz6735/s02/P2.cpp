/*# S02-P2

What are the two problems that prevent this program to be compiled ?
How would you correct it (without modifying `main`) such that the attributes of the `Pokemon` class are **not** public ?

```cpp*/
#include <iostream>
#include <string>
using std::cout, std::endl, std::string, std::ostream;

class Pokemon {
protected:
    int hp; int att; int def;
public:
    Pokemon(int hp, int att, int def): hp(hp), att(att), def(def) {}
    void decrease_def(int amount) { def -= amount; }
    void decrease_hp(int amount) { hp -= amount/def; }
};

class Fukano: public Pokemon {
public:
    Fukano(int hp, int att, int def): Pokemon(hp, att, def) {}
    void leer(Pokemon& other) {
        other.decrease_def(6);
    }
    void ember(Pokemon& other) {
        other.decrease_hp(40);
    }
};

int main() { 
    Fukano p1(55, 70, 45);
    Fukano p2(55, 70, 45);
    p1.leer(p2); p2.ember(p1);
}
//```

