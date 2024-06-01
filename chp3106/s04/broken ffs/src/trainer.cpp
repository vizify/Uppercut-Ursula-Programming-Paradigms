#include <iostream>

using std::cout;
#include "trainer.hpp"

unordered_map<string, Types> nameToType{        //able to call classes with the same name as the string
    {"Ronflex", Types::Ronflex},
    {"Dracofeu", Types::Dracofeu},
    {"Florizarre", Types::Florizarre},
    {"Tortank", Types::Tortank}
};

bool Trainer::encounter(ifstream& file){
    string name;
    file >> name;
    int level;
    file >> level;

    unique_ptr<Pokemon> tempPoke = nullptr;

    if(name == "Ronflex") tempPoke = make_unique<Ronflex>(level);
    else if (name == "Dracofeu") tempPoke = make_unique<Dracofeu>(level);
    else if (name == "Florizarre") tempPoke = make_unique<Florizarre>(level);
    else if (name == "Tortank") tempPoke = make_unique<Tortank>(level);
    else return false;
    
    tempPoke->readStrategy(file);
    tempPoke->setup();

    while(pokemons.size() < MAX_POKEBALL){
        cout << " -- captured : " << *tempPoke << endl;
        capture(move(tempPoke));
        break;
    }if (pokemons.size() == MAX_POKEBALL && pokemons[0] != nullptr){

        pokemons[0]->rest();
        
        bool mainWins = pokemons[0]->fightWith(*tempPoke);
        if(mainWins){
            cout << " -- " << *pokemons[0] << " won against " << *tempPoke << endl;
        }else{
            cout << " -- " << *pokemons[0] << " lost against " << *tempPoke << endl;
            int dead = 1;
            pokemons.erase(pokemons.begin());
            while(dead < MAX_POKEBALL && !tempPoke->isKO()){
                tempPoke->resetE();
                pokemons[0]->fightWith(*tempPoke);
                if(pokemons[0] ->isKO()){
                    dead++;
                    pokemons.erase(pokemons.begin());
                }
            }
        }

        if(!tempPoke->isKO()){
            tempPoke.reset();
            return true;
        }
    }
    return true;
};

void Trainer::capture(unique_ptr <Pokemon> u){
    pokemons.push_back(move(u));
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

void Trainer::fight(unique_ptr<Pokemon> u){
    pokemons[0]->fightWith(*u);

    if(u->isKO()){
        u.reset();
    }else if(pokemons[0]->isKO()){
        int dead = 1;
        pokemons.erase(pokemons.begin());
        while(dead < MAX_POKEBALL && !u->isKO()){
            u->resetE();
            pokemons[0]->fightWith(*u);
            if(pokemons[0] ->isKO()){
                dead++;
                pokemons.erase(pokemons.begin());
            }
        }
    }
}

