#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>

using std::string, std::cout, std::endl, std::stringstream, std::ostream, std::istream, std::min, std::max, std::ifstream;

class Pokemon {
    int baseHP;
    int currentHP;
    int attack;
    int defense;

public:
    Pokemon(int bhp, int att, int def) : baseHP(bhp), currentHP(bhp), attack(att), defense(def) {}
    Pokemon() : baseHP(0), currentHP(0), attack(0), defense(0){}

    bool isKO() const{
        if(currentHP == 0){
            return true;
        } else{
            return false;
        }
    }

    virtual string className() const{
        return "Pokemon";
    }

    string stats() const{
        stringstream ss;
        ss << className() << " (HP: " << currentHP << "/" << baseHP << ", ATK: " << attack << ", DEF: " << defense << ")";
        return ss.str();
    }

    void changeHP(int n){
        this->currentHP += n;
        this->currentHP = min(max(currentHP, 0), baseHP);
    }

    void changeStats(const string& stat, int n) {
        if (stat == "attack"){
            this->attack += n;
            this->attack = min(max(this->attack, 1), 100);
        } else if (stat == "defense"){
            this->defense += n;
            this->defense = min(max(this->defense, 1), 100);
        }
    }

    int getHPLoss (int power, const Pokemon& other) const {
        double P = power;
        double A = this->attack;
        double D = other.defense;
        int hpLoss = max(P * (A - D) / 100.0, 0.0) + 1;
        return hpLoss;
    }

    friend istream& operator >> (istream& input, Pokemon& poke) {
        input >> poke.baseHP >> poke.attack >> poke.defense;
        poke.currentHP = poke.baseHP;
        return input;
    }
};


class Fukano : public Pokemon{                                      //Child class Fukano
public:
    Fukano(int bhp, int atk, int def) : Pokemon(bhp, atk, def){}
    Fukano() : Pokemon(0,0,0){}
    
    string className() const override{
        return "Fukano";
    }

    Pokemon& howl (Pokemon& ){
        this->changeStats("attack", 5);
        return *this;
    }

    Pokemon& ember(Pokemon& other){
        int HPLoss = -getHPLoss(15, other); //should be 4 for second round
        other.changeHP(HPLoss);
        return other;
    }
};

class Nebulak : public Pokemon{                                     //Child class Nebulak
public:
    Nebulak(int bhp, int atk, int def) : Pokemon(bhp, atk, def){}
    Nebulak() : Pokemon(0, 0, 0){}

    string className() const override{
        return "Nebulak";
    }

    Pokemon& scare(Pokemon& other){
        other.changeStats("defense", -5);
        return other;
    }

    Pokemon& suck(Pokemon& other){
        int HPLoss = -getHPLoss(10, other);//should be 4 for the second round
        other.changeHP(HPLoss);
        this->changeHP(0.5*(-HPLoss)+1);//should be 2 for the second round => 40-4+2 = 38 not 37
        return other;
    }
};

int main() {
    Fukano fuka;
    Nebulak nebu;

    ifstream inputFile("fight.txt");
    if (!inputFile.is_open()) return 1;
    inputFile >> fuka >> nebu;
    cout << "Beginning of the fight :" << endl;
    cout << fuka.stats() << endl; cout << nebu.stats() << endl;

    while (!inputFile.eof()) {
        string fukaAttack;
        string nebuAttack;
        cout << "----------------------------------------" << endl;
        inputFile >> fukaAttack >> nebuAttack;
        if (fukaAttack == "howl") if (fuka.howl(nebu).isKO()) break;
        if (fukaAttack == "ember") if (fuka.ember(nebu).isKO()) break;
        if (nebuAttack == "scare") if (nebu.scare(fuka).isKO()) break;
        if (nebuAttack == "suck") if (nebu.suck(fuka).isKO()) break;
        if (fukaAttack.empty() or nebuAttack.empty()) break;
        cout << fuka.stats() << endl; cout << nebu.stats() << endl;
    }

    if (fuka.isKO()) { 
        cout << "Winner is : " << nebu.stats() << endl;
    } else if (nebu.isKO()) { 
        cout << "Winner is : " << fuka.stats() << endl;
    } else {
        cout << "No winner" << endl;
    }
}