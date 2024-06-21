#include <iostream>
#include <fstream>
using std::cout, std::endl, std::ifstream;

#include "trainer.hpp"


int main() {
    Trainer sacha;

    ifstream inputFile("world.txt");
    if (!inputFile.is_open()) {
        cout << "ERROR : no world.txt file found, exiting ..." << endl;
        return 1;
    }

    cout << "Wandering in the high grass ..." << endl;
    bool cont = true;
        
    while (!inputFile.eof() && cont) {
        try {
            cont = sacha.encounter(inputFile); 
        }
        catch (const std::exception& e) {
            cout << "ERROR : " << e.what() << ", exiting ..." << endl;
            return 1;
        }
    }
    Pokemon::infos();
    TeamRocket::infos();
}
