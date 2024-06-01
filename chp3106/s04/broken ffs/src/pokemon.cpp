#include "pokemon.hpp"
#include "attack.hpp"
#include <iostream>

int Pokemon::numPoke = 0;

Pokemon::Pokemon(const string& name, int level): name(name), level(level), currentMove(0), asleep(false), isProtected(false), hp(Stat(true)), atk(Stat(false)), def(Stat(false)) {
    numPoke++;
    } //corrected
string Pokemon::getName() const{
    return this->name;
}
int Pokemon::getLvl() const{
    return this->level;
}

bool Pokemon::isKO()const{
    return this->hp.current <= 0;
}
void Pokemon::rest(){
    this->hp.reset();
    this->def.reset();
    this->atk.reset();
    this->asleep = false;
    currentMove = 0;
}

void Pokemon::levelUp(){
    ++this->level;
    ++this->hp;
    ++this->atk;
    ++this->def;
}

bool Pokemon::attack(Pokemon& other){
    if(this->isKO()  ||other.isKO()){
        return false;
    }

    if(this->asleep){
        this->asleep = false;
        return false;
    }

    //Attack thisAttack;    
    /*if(thisAttack.getFlag()){
        currentMove++;
        thisAttack.resetFlag();
        return true;
    }else{
        return false;
    }*/
    int currentMoveIndex = this->strategy[currentMove];
    this->moves[currentMoveIndex]->execute(*this, other);

    this->currentMove = (this->currentMove + 1) % this->strategy.size();
    return true;
}

bool Pokemon::fightWith(Pokemon& other){
    int roundCounter = 0;
    while (!this->isKO() && !other.isKO() && roundCounter < 200) {
        this->attack(other);
        if (other.isKO() || this->isKO()) {
            if(other.isKO()){
                this->levelUp();
            }
            break;
        }
        other.attack(*this);
        roundCounter++;
    }
    return !this->isKO();
}

void Pokemon::readStrategy(std::istream& input){
    int temp;
    for(int i = 0; i < 3; i++){
        input >> temp;
        this->strategy.push_back(temp);
    }
}

Pokemon::~Pokemon(){
    numPoke--;
}

void Pokemon::infos(){
    cout << "Number of Pokemon in the area : " << numPoke << endl;
}

void Pokemon::resetE(){     //reset Encounter Pokemon
    this->def.reset();
    this->atk.reset();
    this->asleep = false;
    currentMove = 0;
}

std::ostream& operator <<(std::ostream& output,Pokemon& p){
    output << p.getName() << " (hp: " << p.hp.toString() << ", atk: " << p.atk.toString() << ", def: " << p.def.toString() << ", lvl: " << p.getLvl() << ")";
    return output;
}

Ronflex::Ronflex(int lvl):Pokemon::Pokemon("Ronflex", lvl){}
void Ronflex::setup(){
    this->hp.setBase(60);
    this->atk.setBase(45);
    this->def.setBase(30);

    this->moves.push_back(new Headbutt());
    this->moves.push_back(new Sleep());
    this->moves.push_back(new Snore());
}

Dracofeu::Dracofeu(int lvl):Pokemon::Pokemon("Dracofeu", lvl){}
void Dracofeu::setup(){
    this->hp.setBase(50);
    this->atk.setBase(55);
    this->def.setBase(35);

    this->moves.push_back(new Ember());
    this->moves.push_back(new Reinforce());
    this->moves.push_back(new Roar());
}

Florizarre::Florizarre(int lvl):Pokemon::Pokemon("Florizarre", lvl){}
void Florizarre::setup(){
    this->hp.setBase(45);
    this->atk.setBase(45);
    this->def.setBase(35);

    this->moves.push_back(new Drain());
    this->moves.push_back(new SleepPowder());
    this->moves.push_back(new Growl());
}

Tortank::Tortank(int lvl):Pokemon::Pokemon("Tortank", lvl){}

void Tortank::setup(){
    this->hp.setBase(45);
    this->atk.setBase(40);
    this->def.setBase(35);

    this->moves.push_back(new WaterCanon());
    this->moves.push_back(new Carapace());
    this->moves.push_back(new Protect());
}