#pragma once
#include "pokemon.hpp"
class Pokemon;

class Attack {
    int power;
public:
    Attack();
    Attack(int power);
    int getDamage(const Pokemon& caster, const Pokemon& target);
    void execute(Pokemon& caster, Pokemon& target);
    virtual void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};


class Ember: public Attack {
    using Attack::Attack;
public:
    Ember(); // power = 20
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; // does nothing
};

class Drain: public Attack {
    using Attack::Attack;
public:
    Drain(); // power = 15
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; // add 05*dmg+1 to caster's hp
};

class Headbutt: public Attack {
    using Attack::Attack;
public:
    Headbutt(); // power = 25
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; // remove 4 HP to the caster, whatever the damage
};

class Sleep: public Attack {
    using Attack::Attack;
public:
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; // give back 14 HP to the caster, but put him in sleep
};

class Snore: public Attack {
    using Attack::Attack;
public:
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; // reduce the DEF of the target by 1
};

class Reinforce: public Attack {
    using Attack::Attack;
public:
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; // increase the DEF of the caster by 1
};

class Roar: public Attack {
    using Attack::Attack;
public:
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; // increase the ATK of the caster by 1
};

class SleepPowder: public Attack {
    using Attack::Attack;
public:
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; // put the target in sleep
};

class Growl: public Attack {
    using Attack::Attack;
public:
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; // reduce the ATK of the target by 1
};

class Protect : public Attack {
    using Attack::Attack;
public:
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};


class WaterCanon : public Attack {
    using Attack::Attack;
public:
    WaterCanon();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

class Carapace : public Attack {
    using Attack::Attack;
public:
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};