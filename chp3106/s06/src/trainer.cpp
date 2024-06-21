#include "trainer.hpp"
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

#define WARN(x) cout << "WARNING : " << x << endl;

using std::cout, std::endl, std::ifstream;

Trainer::Trainer() {
    for (int i = 0; i < MAX_POKEBALL; ++i) {
        this->pokemons[i] = nullptr;
    }
}

bool Trainer::encounter(ifstream& world) {
    Pokemon* p = nullptr;
    TeamRocket* t = nullptr;

    //read as line in stringstream:
    std::string line;
    std::string token;
    std::getline(world, line);
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    while (ss >> token)
    {
        tokens.push_back(token);
    }

    if (tokens.size() == 0) {
        throw std::invalid_argument("encountered empty line");
        return false;
    }
    
    std::vector<std::string> strats = {};
    int level = 1;
    if(tokens[0] != "TeamRocket"){
        if (tokens.size() == 1) {
            WARN("no level nor strategy given for " + tokens[0] + " in input file, using level=1 and 0 1 2 as default strategy")
        } else {
            level = std::stoi(tokens[1]);
            if (level < 0) {
                throw std::invalid_argument("negative level for " + tokens[0]);
            
            }
        }
        if (tokens[0] == "Ronflex") {
            p = new Ronflex(level);
        } else if (tokens[0] == "Dracofeu") {
            p = new Dracofeu(level);
        } else if (tokens[0] == "Florizarre") {
            p = new Florizarre(level);
        } else if (tokens[0] == "Tortank") {
            p = new Tortank(level);
        }else {
            throw std::invalid_argument("encountered unknown Pokemon (" + tokens[0] + ")");
        }
        if (tokens.size() == 2) {
            WARN("no strategy given for " + tokens[0] + " in input file, using 0 1 2 as default strategy")
        }
        if (tokens.size() > 2) {
            strats = std::vector<std::string> (tokens.begin() + 2, tokens.end());
        }
        //std::cout << "number: " << Pokemon::number << std::endl;

        p->readStrategy(strats, tokens[0]);
        p->setup();

        int i = 0;
        while (i < MAX_POKEBALL) {
            if (pokemons[i] == nullptr) {
                cout << " -- captured : " << *p << endl;
                //std::cout << "number: " << Pokemon::number << std::endl;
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
                    //std::cout << "number before: " << Pokemon::number << std::endl;
                    delete pokemons[n];
                    //std::cout << "number after: " << Pokemon::number << std::endl;
                    for (int c = n; c < MAX_POKEBALL - 1; c++) {
                        pokemons[c] = pokemons[c + 1];
                        if (pokemons[c + 1] == nullptr) break; // optional
                    }
                    pokemons[MAX_POKEBALL - 1] = nullptr;
                    p->restart();
                }
            }
            if(pokemons[0] == nullptr) {
                delete p; p = nullptr;
            }
        }
    } else{
        t = new TeamRocket();
        t->stealPoke(*this);
    }
    return true;
}

Pokemon* Trainer::steal()
{
    if(pokemons[0] != nullptr)
    {
        Pokemon* temp = pokemons[0];
        for(int i = 0; i < int(pokemons.size()) - 1; i ++){
            pokemons[i] = pokemons[i+1];
            if(pokemons[i + 1] == nullptr) break;
        }
        pokemons[pokemons.size()-1] = nullptr;
        //std::cout << "First poke: " << *pokemons[0] << std::endl;
        //std::cout << "Poke stolen: " << *temp << std::endl;
        return temp;
    }
    else
    {
        return nullptr;
    }
}

int TeamRocket::stolenNum = 0;
std::array<Pokemon*, MAX_POKEBALL>TeamRocket::stolenPoke = {};

TeamRocket::TeamRocket() : Trainer(){}

void TeamRocket::infos()
{
    std::cout << "Pokemon stolen by TeamRocket :" << std::endl;
    for(int i = 0; i < stolenNum; i++)
    {
        if(stolenPoke[i] != nullptr){
            std::cout << "- " << *stolenPoke[i] << std::endl;
        }
    }
}

void TeamRocket::stealPoke(Trainer &t)
{
    Pokemon* stolenPokemon = t.steal();
    if(stolenPokemon != nullptr)
    {
        TeamRocket::stolenPoke[stolenNum] = stolenPokemon;
        TeamRocket::stolenNum++;
    }
}