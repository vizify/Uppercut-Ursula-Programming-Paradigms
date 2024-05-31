#include <iostream>

using std::cout;
#include "trainer.hpp"

unordered_map<string, Types> nameToType{        //able to call classes with the same name as the string
    {"Ronflex", Types::Ronflex},
    {"Dracofeu", Types::Dracofeu},
    {"Florizarre", Types::Florizarre},
    //{"Tortank", Types::Tortank}
};

bool Trainer::encounter(const string& name, int level){
    if(name != "Ronflex" && name != "Dracofeu" && name != "Florizarre"){
        cout << "Invalid Pokemon " << name << "!" << endl;
        return false;
    }else{
        Types type = nameToType[name];
        unique_ptr<Pokemon> tempPoke = getPokemonOfType(level, type);
        if(pokemons.size() < MAX_POKEBALL){
            capture(move(tempPoke));
        } else if (pokemons.size() == 5){
            static int index = 0;

            pokemons[0]->rest();
            pokemons[0]->fightWith(*tempPoke);

            if(tempPoke->isKO()){
                tempPoke.reset();
            }else if(pokemons[0]->isKO()){
                int dead = 0;
                while(dead < MAX_POKEBALL && !tempPoke->isKO()){
                    dead++;
                    tempPoke->resetE();
                    pokemons[dead]->fightWith(*tempPoke);
                }

            }
            capture(move(tempPoke), index);
            index = (index + 1) % MAX_POKEBALL;
           return true;
        }
    }
    return true;
};

unique_ptr <Pokemon> Trainer::getPokemonOfType(const int level, Types type){
    switch(type){
        default:
            return nullptr;
        case Types::Ronflex:
            return make_unique<Ronflex>(level);
        case Types::Dracofeu:
            return make_unique<Dracofeu>(level);
        case Types::Florizarre:
            return make_unique<Florizarre>(level);
        //case Types::Tortank:        
    }
}

void Trainer::capture(unique_ptr <Pokemon> u){
    pokemons.push_back(move(u));

}

void Trainer::capture(unique_ptr <Pokemon> u, int index){
    pokemons.at(index) = move(u);
}

void Trainer::print() const { 
    for (const auto& pokemon : pokemons) {
        cout << pokemon->numPoke << endl;
    }
    cout << "size:" << pokemons.size() << endl;
}

void Trainer::destructor(const int &index){
    this->pokemons.erase(pokemons.begin() + index);
}

void Trainer::fight(Pokemon& other){
    pokemons[0]->fightWith(other);
}

