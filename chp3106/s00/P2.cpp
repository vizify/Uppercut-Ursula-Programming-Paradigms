class Person {
    int age;
public:
    Person(int a): age(a) {}
    Person() {}
    void setAge(int a) { age = a; }
};

class Duo {
    Person p1;
    Person p2;
public:
    Duo(int a1, int a2) {
        p1.setAge(a1);
        p2.setAge(a2);
    }
};

int main() {}   // just given for so the whole code can be compiled ...
