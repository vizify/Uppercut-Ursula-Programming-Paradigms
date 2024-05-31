#include <iostream>
#include <fstream>
using std::cout, std::endl, std::ifstream, std::cin;

#include "trainer.hpp"

int main() {
    Trainer trainer;
    /*int index = 0;
    cin >> index;
    for(auto i = 0; i < index; i++){
        string name;
        int level;
        cin >> name >> level;
        trainer.encounter(name, level);
    }
    */

    trainer.encounter("Pikachu", 7);
    /*Pokemon::info();
    trainer.print();
    trainer.destructor(0);
    Pokemon::info();
    trainer.print();
    trainer.print(); */

    
    return 0;
}