#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "stats.hpp"
#include "attack.hpp"

using std::string, std::vector, std::istream;

class Attack;
class Pokemon {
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
    bool stunned;
    Stat hp;
    Stat atk;
    Stat def;
    

public:
    Pokemon(const Pokemon& other);
    Pokemon(const string& name, int level);
    virtual ~Pokemon();

    bool isKO() const;
    void rest();
    void restart();
    void levelUp();
    static void infos();

    bool attack(Pokemon& other);
    bool fightWith(Pokemon& other);

    void readStrategy(std::vector<string> tokens, std::string name);
    virtual void setup() = 0;

    friend std::ostream& operator<<(std::ostream& os, const Pokemon& p);
    static int number;
};


class Ronflex: public Pokemon {
public:
    Ronflex(int level);
    void setup();  // 60, 45, 30 - Headbutt, Sleep, Snore
};

class Dracofeu: public Pokemon {
private:
    Dracofeu(const Dracofeu& other);
public:
    Dracofeu(int level);
    void setup();  // 50, 55, 35 - Ember, Reinforce, Roar
};

class Florizarre: public Pokemon {
public:
    Florizarre(int level);
    void setup();  // 45, 45, 35 - Drain, SleepPowder, Growl
};

class Tortank : public Pokemon {
public:
    Tortank(int level);
    void setup() override;
};
