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
    Pokemon(){}
    void changeHP(int n){
        currentHP = min(currentHP +=n, baseHP);
    }

    bool isKO() const{
        if(currentHP == 0){
            return true;
        } else{
            return false;
        }
    }

    string stats() const{
        stringstream ss;
        ss << "(HP: " << currentHP << "/" << baseHP << ", ATK: " << attack << ", DEF: " << defense << ")";
        return ss.str();
    }

    void changeStats(const string& stat, int n) {
        if (stat == "attack"){
            this->attack = min(max(this->attack += n, 1), 100);
        } else if (stat == "defense"){
            this->defense = min(max(this->defense += n, 1), 100);
        }
    }
    friend istream& operator >> (istream& input, Pokemon& poke) {
        input >> poke.baseHP >> poke.attack >> poke.defense;
        poke.currentHP = poke.baseHP;
        return input;
    }
};


class Fukano : public Pokemon{

};

class Nebulak : public Pokemon{

};

int main(){
    Pokemon p1;
    ifstream inputFile ("stats.txt");
    inputFile >> p1;
    cout << p1.stats() << endl;
}
