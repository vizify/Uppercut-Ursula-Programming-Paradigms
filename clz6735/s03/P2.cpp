/*# S03-P2

Why does this code produce a compilation error ? 
Correct it by modifying **only** the `Pokemon` and `Pokeball` classes.

```cpp*/
#include <iostream>
using std::cout, std::endl;

class Pokemon {
public:
    virtual void salute() const = 0;3
};

class Pokeball {
    Pokemon& pokemon;
public:
    Pokeball(Pokemon& pokemon): pokemon(pokemon) {}
    void whoIsThere() {
        pokemon.salute();
    }
};

class Pikachu : public Pokemon {
    void salute() const {
        cout << "Pikaaaa" << endl;
    }
};

int main() {
    Pikachu pika;
    Pokeball poke(pika);
    poke.whoIsThere();
}
//```

