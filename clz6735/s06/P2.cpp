/*# S06-P2

Correct the code below, following those conditions :

- don't modify the `makeSecret` function
- don't modify any method and attributes of the current class
- change the structure of the `main` function

You can however :

- add two methods to the `UniqueMessage` class
- modify the call of `makeSecret(...)` in the second line of `main`

Expected output should be the message and secret suffix.

```cpp*/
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

    // Add move constructor
    UniqueMessage(UniqueMessage&& other) noexcept : content(std::move(other.content)) {}

    // Add move assignment operator
    UniqueMessage& operator=(UniqueMessage&& other) noexcept {
        if (this != &other) {
            content = std::move(other.content);
        }
        return *this;
    }
};

UniqueMessage makeSecret(UniqueMessage msg) {
    msg.makeSecret(); 
    return msg;
}

int main() {
    UniqueMessage obj("you can buy bonus points with chocolate");
    obj = makeSecret(std::move(obj));
    obj.what();
}

//```

