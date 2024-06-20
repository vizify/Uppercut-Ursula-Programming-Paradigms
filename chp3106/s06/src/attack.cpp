#include "attack.hpp"

Attack::Attack(): power(0) {
}

Attack::Attack(int power): power(power) {
}

int Attack::getDamage(const Pokemon& caster, const Pokemon& target) {
    if (power == 0) {
        return 0;
    }
    double P = (double)power;
    double A = (double)caster.atk.current;
    double LA = (double)caster.level;
    double D = (double)target.def.current;
    double LD = (double)target.level;
    double LM = (double)((LA + LD) / 2);
    return (int)(std::max(P * (A * LA - D * LD) / (100.0 * LM), 0.0) + 1);
    
}

void Attack::execute(Pokemon& caster, Pokemon& target) {
    int dmg = getDamage(caster, target);
    if (!caster.stunned) {
        target.hp.modify(-dmg);
        specialEffect(caster, target, dmg);
    } else {
        caster.stunned = false;
        specialEffect(caster, target, 0);
    }
}

void Attack::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    (void)caster; (void)target; (void)dmg;
}

Ember::Ember(): Attack(20) {
}

void Ember::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    // std::cout << "Ember";
    (void)caster; (void)target; (void)dmg;
}

Drain::Drain(): Attack(15) {
}

void Drain::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    // std::cout << "Drain";
    caster.hp.modify(0.5*dmg+1);
    (void)target;
}

Headbutt::Headbutt(): Attack(25) {}

void Headbutt::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    // std::cout << "Headbutt";
    caster.hp.modify(-4);
    (void)target; (void)dmg;
}

void Sleep::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    // std::cout << "Sleep";
    caster.hp.modify(14);
    caster.asleep = true;
    (void)target; (void)dmg;
}

void Snore::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    // std::cout << "Snore";
    target.def.modify(-1);
    (void)caster; (void)dmg;
}

void Reinforce::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    // std::cout << "Reinforce";
    caster.def.modify(1);
    (void)target; (void)dmg;
}

void Roar::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    // std::cout << "Roar";
    caster.atk.modify(1);
    (void)target; (void)dmg;
}

void SleepPowder::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    // std::cout << "SleepPowder";
    target.asleep = true;
    (void)caster; (void)dmg;
}

void Growl::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    // std::cout << "Growl";
    target.atk.modify(-1);
    (void)caster; (void)dmg;
}


void Carapace::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    caster.def.modify(2);
    (void)dmg; (void)target;
}

void Protect::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    target.stunned = true;
    (void)caster; (void)dmg;
}

WaterCanon::WaterCanon() : Attack(15) {}

void WaterCanon::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    target.def.modify(-1);
    (void)caster; (void)dmg;
}