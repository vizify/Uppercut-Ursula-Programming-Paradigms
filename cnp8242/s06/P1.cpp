#include <utility>

int main() {
    int num = 10;
    
    // Correction on the right of the equal sign
    int& ref = num;
    int* ptr = &num; //pointer takes a reference on the right side
    int*& pref = ptr;
    int&& rref = std::move(num); //std::move casts the arguments into rvalue reference

    // Correction on the left of the equal sign
    const int& ref2 = int(num);  // -> ref2 must be a lvalue reference
    int* pref2 = new int(num); // not pointer to reference but just pointer
    //int* const& pref2 = new int(num); //also works
}