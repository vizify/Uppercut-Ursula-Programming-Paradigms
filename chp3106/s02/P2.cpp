#include <iostream>
#include <string>
using std::cout, std::endl, std::string, std::ostream;

class Pokemon {
protected:
    int hp; int att; int def;
public:
    Pokemon(int hp, int att, int def): hp(hp), att(att), def(def) {}

    void reduceDef (int dp){
        def -= dp;
    }

    void reduceHealth (int dmg){
        hp -= dmg/def;
    }

    //friend class Fukano;
};

class Fukano: public Pokemon {
public:
    Fukano(int h, int a, int d) : Pokemon(h, a, d) {}
    void leer(Pokemon& other) {
        int db = 6;
        other.reduceDef(db);
    }
    void ember(Pokemon& other) {
        int dmg = 40;
        other.reduceHealth (dmg);
    }
};

int main() { 
    Fukano p1(55, 70, 45);
    Fukano p2(55, 70, 45);
    p1.leer(p2); p2.ember(p1);
}