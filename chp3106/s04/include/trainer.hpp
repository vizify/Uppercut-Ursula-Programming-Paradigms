#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include "pokemon.hpp"
#include "macros.h"

using std::vector, std::unique_ptr, std::make_unique, std::unordered_map, std::cout, std::endl, std::move;

enum class Types{
    Ronflex,
    Dracofeu,
    Florizarre,
    //Tortank,
};
class Trainer{
    vector<unique_ptr<Pokemon>> pokemons;
    friend class Pokemon;
public:
    void destructor(const int &index);
    bool encounter(const string& name, int level);
    void capture(unique_ptr <Pokemon> u);
    void capture(unique_ptr <Pokemon> u, int index);
    void print() const;
    void fight(unique_ptr<Pokemon> u);
    unique_ptr<Pokemon> getPokemonOfType(const int level, Types type);
};