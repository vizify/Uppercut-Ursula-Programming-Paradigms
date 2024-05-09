#include <iostream>
using std::cout, std::endl;

class Storage {
    int n;                         //use different indicators for the attributes and the functions
    double x;
public:
    Storage(int n, double x) {
        this->n = n; this->x = x;             
    }
    void add(double x) { this->x += x; }
    void add(int n) { this->n += n; }
    void print() const {
        cout << "n = " << this->n << ", x = " << this->x << endl;
    }
};

int main() {
    Storage s(1, 2); s.print();
    
    s.add(1); s.add(2.0); s.print();
}