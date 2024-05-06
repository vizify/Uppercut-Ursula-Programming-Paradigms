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
    Employee(string n, int a, double salary): Person(n, a), salary(salary) {} //Employee only have salary as parameter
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