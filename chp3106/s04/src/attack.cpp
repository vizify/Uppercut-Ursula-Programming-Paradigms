#include "attack.hpp"


void Attack::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    (void)caster; (void)target; (void)dmg;
}

void Attack::execute(Pokemon& caster, Pokemon& target){
    /*int dmg = this->getDamage(caster, target);
    target.hp.modify(-dmg);
    this->specialEffect(caster, target, dmg);
    flag = true; */
    int dmg = getDamage(caster, target);
    if(!target.isProtected){
        target.hp.modify(-dmg);
    }else{
        target.isProtected = false;
    }
    specialEffect(caster, target, dmg);
}

int Attack::getDamage(const Pokemon& caster, const Pokemon& target){
    double P, A, LA, D, LD, LM;
    P = this->power;
    A = caster.atk.current;
    LA = caster.getLvl();
    D = target.def.current;
    LD = target.getLvl();
    LM = (LA + LD)/2;
    if(P == 0){  
        return 0;
    }
    return max(P*(A*LA - D*LD)/(100.0 * LM), 0.0) + 1;

}

bool Attack::resetFlag(){
    return flag = false;
}
bool Attack::getFlag(){
    return flag;
}

Ember::Ember():Attack::Attack(20){}
void Ember::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    (void)caster; (void)target; (void)dmg;
}

Drain::Drain():Attack::Attack(15){}
void Drain::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    caster.hp.modify(0.5*dmg+1);
    (void)target;
}

Headbutt::Headbutt():Attack::Attack(25){}
void Headbutt::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    caster.hp.modify(-4);
    (void)target;
    (void)dmg;
}

Sleep::Sleep():Attack::Attack(0){}
void Sleep::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    caster.hp.modify(14);
    caster.asleep = true;
    (void)dmg;
    (void)target;
}

Snore::Snore():Attack::Attack(0){}
void Snore::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    target.def.modify(-1);
    (void)caster;
    (void)dmg;
}

Reinforce::Reinforce():Attack::Attack(0){}
void Reinforce::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    caster.def.modify(1);
    (void)target;
    (void)dmg;
}

Roar::Roar():Attack::Attack(0){}
void Roar::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    caster.atk.modify(1);
    (void)target; 
    (void)dmg;
}

SleepPowder::SleepPowder():Attack::Attack(0){}
void SleepPowder::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    (void)caster;
    target.asleep = true;
    (void)dmg;
}

Growl::Growl():Attack::Attack(0){}
void Growl::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    (void)caster;
    target.atk.modify(-1);
    (void)dmg;
}

WaterCanon::WaterCanon():Attack::Attack(15){}
void WaterCanon::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    (void)caster;
    target.def.modify(-1);
    (void)dmg;
}

Carapace::Carapace():Attack::Attack(0){}
void Carapace::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    caster.def.modify(2);
    (void)target;
    (void)dmg;
}

Protect::Protect():Attack::Attack(0){}
void Protect::specialEffect(Pokemon& caster, Pokemon& target, int dmg){
    caster.isProtected = true;
    (void)target;
    (void)dmg;
}