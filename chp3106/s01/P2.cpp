#include <iostream>
#include <string>
#include <vector>
using std::cout, std::endl, std::string, std::vector, std::cin;

class Message {
    vector<string> content;
public:
    Message(vector<string>& content): content(content) {}
    
    int size() const { return content.size(); }

    const string& word(const int& i) const {
        return content[i];
    }
    string& word(const int& i) {        //overloaded the const word function with a non-const word function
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