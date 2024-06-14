#include <iostream>
#include <string>
using std::cout, std::endl, std::string;

class UniqueMessage {
    string content;
public:
    UniqueMessage(const string& content): content(content) {}
    void what() const { cout << "UniqueMessage : " << content << endl; }
    void makeSecret() { content += " (don't tell anyone !)"; }

    UniqueMessage(const UniqueMessage& other) = delete;
    UniqueMessage& operator=(const UniqueMessage& other) = delete;

    //add move constructors
    UniqueMessage(UniqueMessage&& other) = default;
    UniqueMessage& operator =(UniqueMessage&& other) = default;
};

UniqueMessage makeSecret(UniqueMessage msg){
    msg.makeSecret(); return msg;
}

int main() {
    UniqueMessage obj("you can buy bonus points with chocolate");
    obj = makeSecret(static_cast<UniqueMessage&&>(obj));    //cast obj into rref
    obj.what();
}