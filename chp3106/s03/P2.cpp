#include <iostream>
using std::cout, std::endl;

class Pokemon {
public:
    virtual void salute() const = 0;    //add const so that salute can be override by Pikachu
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