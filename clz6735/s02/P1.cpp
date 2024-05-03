/*# S02-P1

This code cannot compile. Explain why, and correct the `Employee` class implementation (only) such that the code produces
the expected output, which is :

```
Hi, my name is name, and I'm 27 years old, and I'm earning 1234.56
```

```cpp*/
#include <iostream>
#include <string>
using std::cout, std::endl, std::string, std::ostream;

class Person {
protected:
    string name;
    int age;
public:
    Person(const string& name, int age): name(name), age(age) {}
    ostream& sayHi(ostream& out) const {
        out << "Hi, my name is " << name << ", and I'm " << age << " years old";
        return out;
    }
};

class Employee: public Person {
    double salary;
public:
    Employee(const string& name, int age, double salary): Person(name, age), 
    salary(salary) {}
    ostream& sayHi(ostream& out) const {
        out << "Hi, my name is " << name << ", and I'm " << age << " years old"
            << ", and I'm earning " << salary;
        return out;
    }
};

int main() {
    Employee e("name", 27, 1234.56);
    e.sayHi(cout) << endl;
}
//```

