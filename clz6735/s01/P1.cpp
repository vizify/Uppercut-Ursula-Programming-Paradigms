/*# S01-P1

What is the problem with the following code ?

```cpp*/
#include <iostream>
using std::cout, std::endl;

class Storage {
    int n;
    double x;
public:
    Storage(int n, double x) {
        this->n = n; this->x = x;
    }
    void add(double x) { this->x += x; }
    void add(int n) { this->n += n; }
    void print() const {
        cout << "n = " << n << ", x = " << x << endl;
    }
};

int main() {
    Storage s(1, 2); s.print();
    
    s.add(1); s.add(2.0); s.print();
}
/*```

How would you correct the `Storage` class such that the program output the expected result ?

:warning: You **must not modify** the `main` function.*/

