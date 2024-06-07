#include <iostream>
using std::cout, std::endl, std::cin;

/*int main() {
    try {
        int grade;
        cout << "Which grade do you have for the exam ? ";
        cin >> grade;
        if (grade > 4 or grade < 1) throw grade;
        cout << "nice, you passed !" << endl;
    } 
    catch (int grade) {
        cout << "Grade " << grade << " : ";
        if (grade > 4) cout << "why did you study only two weeks before the exam ?";
        if (grade < 1) cout << "naaah, that's bs ...";
        cout << endl;
    }
}*/

class Disappointment{       //Created a new exception class with a print method.
    int g;
public:
    Disappointment() : g(0) {};
    Disappointment(int x) : g(x){};
    void print() const{
        if(this->g > 4) cout << "Grade " << g << " : why did you study only two weeks before the exam ?" << endl;
        else if (this->g < 1) cout << "naaah, that's bs ..." << endl;
        }
};

int main() {
    try {
        int grade;
        cout << "Which grade do you have for the exam ? ";
        cin >> grade;
        if (grade > 4 or grade < 1) throw Disappointment(grade);
        cout << "nice, you passed !" << endl;
    }
    catch (const Disappointment& e) {
        e.print();
    }
}
