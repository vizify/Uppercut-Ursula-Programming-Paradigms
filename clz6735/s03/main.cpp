#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using std::cout, std::endl;
using std::ifstream, std::vector, std::string;

#include "pokemon.hpp"

Pokemon* readFromFile(ifstream& input) {
    Pokemon* p = nullptr;
    string name; input >> name;
    int level; input >> level;
    if (name == "Ronflex") {
        p = new Ronflex(level);
    } else if (name == "Dracofeu") {
        p = new Dracofeu(level);
    } else if (name == "Florizarre") {
        p = new Florizarre(level);
    } else {
        return p;
    }
    p->readStrategy(input);
    p->setup();
    return p;
}

int main() {
    Pokemon* main;
    vector<Pokemon*> opponents;

    // Read Pokemon list from a file ...
    ifstream inputFile("fight.txt");
    if (!inputFile.is_open()) return 1;
    main = readFromFile(inputFile);
    cout << "Main Pokemon :" << endl
         << " -- " << *main << endl;
    cout << "Opponents :" << endl;
    while (!inputFile.eof()) {
        Pokemon* p = readFromFile(inputFile);
        if (p != nullptr) {
            opponents.push_back(p);
            cout << " -- " << *p << endl;
        } 
    }

    // Main fights each Pokemon in the area
    cout << "Fights : " << endl;
    for (Pokemon*& one: opponents) {
        main->rest();
        bool win = main->fightWith(*one);
        if (win) {
            cout << " -- " << *main << " won against " << *one << endl;
            main->levelUp();
        } else {
            cout << " -- " << *main << " lost against " << *one << endl;
            cout << "GAME OVER" << endl;
            return 0;
        }
    }
    cout << "CHAMPION !" << endl;
}