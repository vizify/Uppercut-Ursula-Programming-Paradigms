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
    try{
        while (!inputFile.eof() && cont) {
            cont = sacha.encounter(inputFile);
        }
        Pokemon::infos();
    }catch(const string& name){
        cout << "ERROR : encountered unknown Pokemon (" << name << "), exiting ..." << endl;
        return 1;
    }
}
