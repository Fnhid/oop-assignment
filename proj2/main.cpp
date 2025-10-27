#include "inf_int.h"
#include <iostream>
using namespace std;

int main() {
    // 1. Constructor test
    inf_int a(100), b(50), c(-30), d("999999999999999999");
    cout << "a=" << a << " b=" << b << " c=" << c << " d=" << d << endl << endl;

    // 2. Assignment
    inf_int e;
    e = a;
    cout << "e = a: " << e << endl << endl;

    // 3. Comparison operators
    // cout << "=== Comparison ===" << endl;
    // cout << "a == b: " << (a == b) << endl;
    // cout << "a != b: " << (a != b) << endl;
    // cout << "a > b: " << (a > b) << endl;
    // cout << "a < b: " << (a < b) << endl;
    // cout << "a >= b: " << (a >= b) << endl;
    // cout << "a <= b: " << (a <= b) << endl << endl;

    // // 4. Arithmetic operators
    // cout << "=== Arithmetic ===" << endl;
    // cout << "a + b = " << (a + b) << endl;
    // cout << "a - b = " << (a - b) << endl;
    // cout << "a * b = " << (a * b) << endl;
    // cout << "a / b = " << (a / b) << endl;
    // cout << "a % b = " << (a % b) << endl << endl;
    //
    // // 5. Compound assignment
    // cout << "=== Compound Assignment ===" << endl;
    // inf_int f(10);
    // f += inf_int(5);
    // cout << "f += 5: " << f << endl;
    // f -= inf_int(3);
    // cout << "f -= 3: " << f << endl;
    // f *= inf_int(2);
    // cout << "f *= 2: " << f << endl;
    // f /= inf_int(4);
    // cout << "f /= 4: " << f << endl << endl;
    //
    // // 6. Increment/Decrement
    // cout << "=== Increment/Decrement ===" << endl;
    // inf_int g(10);
    // cout << "g: " << g << endl;
    // cout << "++g: " << (++g) << endl;
    // cout << "g++: " << (g++) << endl;
    // cout << "g: " << g << endl;
    // cout << "--g: " << (--g) << endl;
    // cout << "g--: " << (g--) << endl;
    // cout << "g: " << g << endl << endl;
    //
    // // 7. Unary operators
    // cout << "=== Unary ===" << endl;
    // inf_int h(42);
    // cout << "h: " << h << endl;
    // cout << "-h: " << (-h) << endl;
    // cout << "+h: " << (+h) << endl << endl;

    // 8. Stream input
    cout << "Enter a number: ";
    inf_int input;
    cin >> input;
    cout << "You entered: " << input << endl << endl;

    // 9. Edge cases
    // cout << "=== Edge Cases ===" << endl;
    // inf_int zero(0), one(1), neg(-100);
    // cout << "0 + 0 = " << (zero + zero) << endl;
    // cout << "1 * 1000 = " << (one * inf_int(1000)) << endl;
    // cout << "-(-100) = " << (-neg) << endl;
    // cout << "Large: " << (d * d) << endl;

    return 0;
}
