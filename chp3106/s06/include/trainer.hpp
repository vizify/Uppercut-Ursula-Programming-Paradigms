#pragma once

#include <string>
#include <pokemon.hpp>
#include <array>
#include "macros.h"
#include <iostream>


class Pokemon;

class Trainer
{
private:
    std::array<Pokemon*, MAX_POKEBALL> pokemons;
public:
    Trainer(/* args */);

    bool encounter(std::ifstream &inputFile);

    Pokemon* steal();
    
};

class TeamRocket : public Trainer
{
private:
    static std::array<Pokemon*, MAX_POKEBALL> stolenPoke;
public:
    static int stolenNum;
    
    TeamRocket();

    static void infos();
    void stealPoke(Trainer &t);
};