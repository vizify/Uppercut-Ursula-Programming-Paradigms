#include "trainer.hpp"
#include <string>
#include <iostream>
#include <fstream>
using std::cout, std::endl, std::ifstream;

Trainer::Trainer() {
    for (int i = 0; i < MAX_POKEBALL; ++i) {
        this->pokemons[i] = nullptr;
    }
}

bool Trainer::encounter(ifstream& world) {
    Pokemon* p = nullptr;
    bool tempFlag = false;
    string name; world >> name;
    int level; world >> level;
    if(world.fail()){
        world.clear();
        level = 1;
        tempFlag = true;
    } else if(level < 0){
        throw string("ERROR : negative level for ") + name + ", exiting ...";
    }
    if (name == "Ronflex") {
        p = new Ronflex(level);
    } else if (name == "Dracofeu") {
        p = new Dracofeu(level);
    } else if (name == "Florizarre") {
        p = new Florizarre(level);
    } else if (name == "Tortank") {
        p = new Tortank(level);
    } else {
        throw string("ERROR : encountered unknown Pokemon (") + name + "), exiting ...";
    }
    if(tempFlag){
        p->defaultFlag = true;
    }
    
    try{
        p->readStrategy(world);
    } catch (const string& readStrat){
        if(p->incompStrat){
            throw string("ERROR : incomplete strategy for ") + name + " (" + readStrat + "), exiting ...";
        }else if(p->wrongStrat){
            throw string("ERROR : wrong strategy input for ") + name + " (" + readStrat + "), exiting ...";
        }
        cout << readStrat << endl;
    }
    p->setup();

    int i = 0;
    while (i < MAX_POKEBALL) {
        if (pokemons[i] == nullptr) {
            cout << " -- captured : " << *p << endl;
            pokemons[i] = p;
            break;
        }
        i++;
    }

    if (i == MAX_POKEBALL) {
        int n = 0;
        while (n < MAX_POKEBALL && pokemons[n] != nullptr) {
            pokemons[n]->rest();
            bool mainWins = pokemons[n]->fightWith(*p);
            if (mainWins) {
                cout << " -- " << *pokemons[n] << " won against " << *p << endl;
                pokemons[n]->levelUp();
                delete p; p = nullptr;
                break;
            } else {
                cout << " -- " << *pokemons[n] << " lost against " << *p << endl;
                delete pokemons[n];
                for (int c = n; c < MAX_POKEBALL - 1; c++) {
                    pokemons[c] = pokemons[c + 1];
                    if (pokemons[c + 1] == nullptr) break; // optional
                }
                pokemons[MAX_POKEBALL - 1] = nullptr;
                p->restart();
            }
        }
    }

    return true;
}