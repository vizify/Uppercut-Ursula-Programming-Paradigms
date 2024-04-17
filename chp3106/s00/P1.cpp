#include <iostream>
#include <string>
#include <vector>
using std::cout, std::endl, std::string, std::vector;

class Wizard {
public:
    int hitPoints;
    vector<string> spells;
    Wizard(int hp, vector<string> sp) {
        hitPoints = hp; spells = sp;
    }
    void upgrade(string newSpell) {
    hitPoints += 2;
    spells.push_back(newSpell);
}
};

int main() {
    Wizard medivh(23, {"portal", "polymorph"});
    medivh.upgrade("shield");

    // Additional code to be used to print medivh's characteristics 
    cout << "hp : " << medivh.hitPoints << ", spells : ";
    for (auto &s : medivh.spells) {
        cout << s << ", ";
    }
    cout << endl;
}