#include <cmath>
#include <fstream>
#include <iostream>
#include <string>

using std::cout;
using std::endl;
using std::string;
using std::to_string;

class Pokemon {
  int baseHP;
  int currentHP;
  int attack;
  int defense;

public:
  Pokemon() : baseHP(0), currentHP(0), attack(0), defense(0) {}
  Pokemon(int baseHP, int attack, int defense)
      : baseHP(baseHP), currentHP(baseHP), attack(attack), defense(defense) {}

  bool isKO() const { return currentHP == 0; }

  string stats() const {
    return "(HP: " + to_string(currentHP) + "/" + to_string(baseHP) +
           ", ATK: " + to_string(attack) + ", DEF: " + to_string(defense) + ")";
  }

  // overload input operator to read stats:
  friend std::istream &operator>>(std::istream &in, Pokemon &p) {
    in >> p.baseHP >> p.attack >> p.defense;
    p.currentHP = p.baseHP;

    return in;
  }

  void changeHP(int delta) {
    currentHP += delta;
    if (currentHP < 0) {
      currentHP = 0;
    } else if (currentHP > baseHP) {
      currentHP = baseHP;
    }
  }

  void changeStat(const string &stat, int delta) {
    if (stat == "attack") {
      attack += delta;
      if (attack < 1) {
        attack = 1;
      }
      if (attack > 100) {
        attack = 100;
      }
    } else if (stat == "defense") {
      defense += delta;
      if (defense < 1) {
        defense = 1;
      }
      if (defense > 100) {
        defense = 100;
      }
    }
  }

  int getHPLoss(int power, const Pokemon &other) const {
    // formula: hpLoss = floor(max(P * (A - D) / 100.0, 0.0) + 1)

    return (int)(std::max((double)power *
                              (double)((double)this->attack -
                                       (double)other.defense) /
                              100.0,
                          0.0) +
                 1);
  }
};

class Fukano : public Pokemon {
  using Pokemon::Pokemon;

public:
  Pokemon &howl(Pokemon &other) {
    this->changeStat("attack", 5);
    return *this;
    (void)other;
  }
  Pokemon &ember(Pokemon &other) {
    other.changeHP(-getHPLoss(15, other));
    return *this;
  }

  string stats() const { return "Fukano " + Pokemon::stats(); }
};

class Nebulak : public Pokemon {
  using Pokemon::Pokemon;

public:
  Pokemon &scare(Pokemon &other) {
    other.changeStat("defense", -5);
    return *this;
  }
  Pokemon &suck(Pokemon &other) {
    int hp = getHPLoss(10, other);
    other.changeHP(-hp);

    this->changeHP(0.5 * hp + 1);
    return *this;
  }

  string stats() const { return "Nebulak " + Pokemon::stats(); }
};

#include <fstream>
using std::ifstream;

int main() {
  Fukano fuka;
  Nebulak nebu;

  ifstream inputFile("fight.txt");
  if (!inputFile.is_open())
    return 1;
  inputFile >> fuka >> nebu;
  cout << "Beginning of the fight :" << endl;
  cout << fuka.stats() << endl;
  cout << nebu.stats() << endl;

  while (!inputFile.eof()) {
    string fukaAttack;
    string nebuAttack;
    cout << "----------------------------------------" << endl;
    inputFile >> fukaAttack >> nebuAttack;
    if (fukaAttack == "howl")
      if (fuka.howl(nebu).isKO())
        break;
    if (fukaAttack == "ember")
      if (fuka.ember(nebu).isKO())
        break;
    if (nebuAttack == "scare")
      if (nebu.scare(fuka).isKO())
        break;
    if (nebuAttack == "suck")
      if (nebu.suck(fuka).isKO())
        break;
    if (fukaAttack.empty() or nebuAttack.empty())
      break;
    cout << fuka.stats() << endl;
    cout << nebu.stats() << endl;
  }
  cout << fuka.stats() << endl;
  cout << nebu.stats() << endl;

  if (fuka.isKO()) {
    cout << "Winner is : " << nebu.stats() << endl;
  } else if (nebu.isKO()) {
    cout << "Winner is : " << fuka.stats() << endl;
  } else {
    cout << "No winner" << endl;
  }
}
