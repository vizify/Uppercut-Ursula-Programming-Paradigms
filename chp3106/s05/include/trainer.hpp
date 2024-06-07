#pragma once

#include <string>
#include <pokemon.hpp>
#include <array>
#include "macros.h"
#include <sstream>


class Pokemon;

class Trainer
{
private:
    std::array<Pokemon*, MAX_POKEBALL> pokemons;
public:
    Trainer(/* args */);

    bool encounter(std::ifstream &inputFile);
    
    
};
