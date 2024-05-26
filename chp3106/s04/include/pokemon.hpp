#pragma once
#include "stats.hpp"
#include "attack.hpp"
#include <ostream>
#include <istream>
#include <vector>
#include <string>

using std::istream, std::vector, std::string;

class Attack;
class Pokemon{
    string name;
    int level;

    friend Attack;
protected:
    vector<Attack*> moves;
    vector<int> strategy;
private:
    int currentMove;
public:
    bool asleep;
    Stat hp;
    Stat atk;
    Stat def;

public:
    /*Pokemon(const string& name, int level) : name(name), level(level), currentMove(0){
        this->name = name;
        this->level = level;
    };*/
    Pokemon(const string&name, int level);
    string getName() const; 
    int getLvl() const;

    bool isKO() const;
    void rest();
    void levelUp();

    bool attack(Pokemon& other);
    bool fightWith(Pokemon& other);

    void readStrategy(istream& input);

    virtual void setup() = 0;

};

std::ostream& operator <<(std::ostream& output, Pokemon& p);

class Ronflex:public Pokemon{
public:
    Ronflex(int lvl);
    void setup() override;
};

class Dracofeu:public Pokemon{
public:
    Dracofeu(int lvl);
    void setup() override;
};

class Florizarre:public Pokemon{
public:
    Florizarre(int lvl);
    void setup() override;
};