#include <iostream>
#include <string>
using std::cout, std::endl, std::cin, std::string;

class Pokemon {
protected:
    string name;
public:
    Pokemon(string name) : name(name) {}
    Pokemon() : name("Pokemon"){};      //default constructor
    virtual void print() const { cout << name << endl; }
    /*string getName() const{         //method for reading the private attribute "name"
        return this->name;
    }
    string nameChange(string newName){      //method for changing the value of the private attribute "name"
        return this->name = newName;
    }*/
};

class Pokeball : public Pokemon {
public:
    Pokeball(string name) : Pokemon(name){}; //Constructor for captured Pokemon
    /*{      //variable constructor for Pokeball class
        this->nameChange(name);
    };*/
    void print() const override{ cout << "[" << name << "]" << endl; }     
};

int main() {
    try {
        cout << "Wandering in the high grass ..." << endl;
        cout << "Oh, a new wild Pokemon appears ! Which one is it ?" << endl;

        string name;
        cin >> name;
        throw Pokeball(name);
    } catch (Pokeball p) {      //catch Pokeball class instead of the Pokemon class
        cout << "Great ! Caught a new Pokemon : " ; p.print();
    }
}