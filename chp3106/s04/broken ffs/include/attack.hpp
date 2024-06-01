#pragma once
#include "pokemon.hpp"
#include <algorithm>

using std::max;

class Pokemon;
class Attack{
    int power;
    bool flag;
public:
    void setPower(int power){
        this->power = power;
    }
    Attack(int power):power(power){
        this->power = power;
    };
    Attack():power(0), flag(false){};

    int getDamage(const Pokemon& caster, const Pokemon& target);

    void execute(Pokemon& caster, Pokemon& target);
    virtual void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
    bool resetFlag();
    bool getFlag();
};

class Ember:public Attack{
public:
    Ember();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class Drain:public Attack{
public:
    Drain();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class Headbutt:public Attack{
public:
    Headbutt();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class Sleep:public Attack{
public:
    Sleep();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class Snore:public Attack{
public:
    Snore();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class Reinforce:public Attack{
public:
    Reinforce();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class Roar:public Attack{
public:
    Roar();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class SleepPowder:public Attack{
public:
    SleepPowder();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class Growl:public Attack{
public:
    Growl();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class WaterCanon:public Attack{
public:
    WaterCanon();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class Carapace:public Attack{
public:
    Carapace();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class Protect:public Attack{
public:
    Protect(); 
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};