#include <iostream>

using std::cout;
#include "trainer.hpp"


enum class Types{
    Ronflex,
    Dracofeu,
    Florizarre,
    //Tortank,
};
unordered_map<string, Types> nameToType{        //able to call classes with the same name as the string
    {"Ronflex", Types::Ronflex},
    {"Dracofeu", Types::Dracofeu},
    {"Florizarre", Types::Florizarre},
    //{"Tortank", Types::Tortank}
};

void Trainer::encounter(const string& name, int level){
    Types type = nameToType[name];
    switch(type){
        default:
            break;
        case Types::Ronflex:
            pokemons.push_back(make_unique<Ronflex>(level));
            break;
        case Types::Dracofeu:
            pokemons.push_back(make_unique<Dracofeu>(level));
            break;
        case Types::Florizarre:
            pokemons.push_back(make_unique<Florizarre>(level));
            break;
        //case Types::Tortank:
    }
}

/* void Trainer::print() const { 
    for (const auto& pokemon : pokemons) {
        cout << "Name: " << pokemon->getName() 
                  << ", Level: " << pokemon->getLvl() << std::endl;
    }
} */
