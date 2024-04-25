#include <iostream>
using std::cout, std::endl;

class Storage {
    int nn;                         //use different indicators for the attributes and the functions
    double xx;
public:
    Storage(int n, double x) {
        nn = n; xx = x;             
    }
    void add(double x) { xx += x; }
    void add(int n) { nn += n; }
    void print() const {
        cout << "n = " << nn << ", x = " << xx << endl;
    }
};

int main() {
    Storage s(1, 2); s.print();
    
    s.add(1); s.add(2.0); s.print();
}