/*# S03-P1

The expected output from the following code is :

```
Pikaaaa
Raichuuuu
```

Explain why it's not the case, and how would you modify the `Pikachu` class
and the `meeting` method (only !) such that the code output the expected 
result.

```cpp*/
#include <iostream>
using std::cout, std::endl;

class Pikachu {
public:
    virtual void salute() {
        cout << "Pikaaaa" << endl;
    }
};

class Raichu: public Pikachu {
public:
    void salute() override {
        cout << "Raichuuuu" << endl;
    }
};

void meeting(Pikachu& p1, Pikachu& p2) {
    p1.salute(); p2.salute();
}

int main() {
    Pikachu pika;
    Raichu rai;
    meeting(pika, rai);
}
//```

