#pragma once
#include <vector>
#include <string>
#include <memory>
#include "pokemon.hpp"

using std::vector, std::unique_ptr, std::make_unique, std::unordered_map;


class Trainer{
    vector<unique_ptr<Pokemon>> pokemons;
public:
    void encounter(const string& name, int level);

    //void print() const;
};