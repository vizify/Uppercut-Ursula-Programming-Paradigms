/*# S01-P2

What is the problem with the following code ?

```cpp*/
#include <iostream>
#include <string>
#include <vector>
using std::cout, std::endl, std::string, std::vector;

class Message {
    vector<string> content;
public:
    Message(vector<string>& content): content(content) {}
    
    int size() const { return content.size(); }

    const string& word(const int& i) const {
        return content[i];
    }

    // Add a non-const version of the word method
    string& word(const int& i) {
        return content[i];
    }

    void print() const {
        for (int i=0; i<size(); i++) { cout << word(i) << " "; }
        cout << endl;
    }
};

int main() {
    vector<string> content = {"Cio", "tutti", "come", "va", "?"};
    Message msg = content;

    msg.print();
    msg.word(0) = "Buongiorno";
    msg.print();
}
/*```

Which overloading do you have to add, in order to correct the problem ?

:warning: You **must not modify** the `main` function or the signature of the `print` method.*/

