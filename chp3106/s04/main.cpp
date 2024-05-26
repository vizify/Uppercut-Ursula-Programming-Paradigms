#include <iostream>
#include <fstream>
using std::cout, std::endl, std::ifstream;

#include "trainer.hpp"

int main() {
    Trainer trainer;
    trainer.encounter("Pikachu", 5);
    trainer.encounter("Charmander", 7);
    //trainer.print(); 
    return 0;
}