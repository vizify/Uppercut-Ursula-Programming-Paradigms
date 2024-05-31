/*# S05-P2

Look at the following code. How would you correct it such that it compiles and prints the expected result when catching a `Pokemon`,
for instance if the name is `Pikachu` :

```
Great ! Caught a new Pokemon : [Pikachu]
```

```cpp*/
#include <iostream>
#include <string>
using std::cout, std::endl, std::cin, std::string;

class Pokemon {
    string name;
public:
    Pokemon(string name) : name(name) {}
    virtual void print() const { cout << name << endl; }
protected:
    string getName() const { return name; }
};

class Pokeball : public Pokemon {
public:
    Pokeball(string name) : Pokemon(name) {}
    void print() const override { cout << "[" << getName() << "]" << endl; }
};

int main() {
    try {
        cout << "Wandering in the high grass ..." << endl;
        cout << "Oh, a new wild Pokemon appears ! Which one is it ?" << endl;

        string name;
        cin >> name;
        throw Pokeball(name);
    } catch (const Pokemon& p) {
        cout << "Great ! Caught a new Pokemon : " ; p.print();
    }
}
//```

