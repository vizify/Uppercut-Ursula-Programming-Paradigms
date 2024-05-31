/*# S05-P1

Look at the following `main` function :

```cpp*/
#include <iostream>
using std::cout, std::endl, std::cin;

class Disappointment {
public:
    Disappointment(int grade) : grade(grade) {}

    void print() const {
        cout << "Grade " << grade << " : ";
        if (grade > 4) cout << "why did you study only two weeks before the exam ?";
        if (grade < 1) cout << "naaah, that's bs ...";
        cout << endl;
    }

private:
    int grade;
};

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
}
```

How would you implement a `Disappointment` exception class such that this simplified `main` function would produce the same result as the one above ?

```cpp*/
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
//```

