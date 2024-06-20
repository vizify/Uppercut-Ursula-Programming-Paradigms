/*# S06-P1

Correct the code below following the indications.

```cpp*/
#include <utility>

int main() {
    int num = 10;
    
    // Correction on the right of the equal sign
    // -> all reference or pointers should point to the value of `num`.  

    int& ref = num;
    int* ptr = &num;
    int*& pref = ptr;
    int&& rref = 10;

    // Correction on the left of the equal sign
    // -> you should only define references here
    const int& ref2 = int (num);  // -> ref2 must be a lvalue reference
    int* pref2 = new int(num);
}
//```

