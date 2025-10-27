#ifndef _INF_INT_H_
#define _INF_INT_H_

#define V_VANILLA
#define V_CAPACITY
#define V_SBO
#define V_FULL

#include <iostream>
#include <cstring>
using namespace std;

class inf_int
{
private:
    char* digits;       // You may modify this to "string digits;" if you want.
    unsigned int length;
    bool thesign;       // true if positive, false if negative.
    // ex) 15311111111111111 -> digits="11111111111111351", length=17, thesign=true;
    // ex) -12345555555555 -> digits="55555555554321", length=14, thesign=false

public:
    // ==========================================
    // Constructors & Destructor
    // ==========================================
    inf_int();                              // assign 0 as a default value
    inf_int(int n);
    inf_int(const char* str);
    inf_int(const inf_int& other);          // copy constructor
    ~inf_int();                             // destructor

    // ==========================================
    // Assignment Operator
    // ==========================================
    inf_int& operator=(const inf_int& rhs); // assignment operator

    // ==========================================
    // Comparison Operators
    // ==========================================
    friend bool operator==(const inf_int& lhs, const inf_int& rhs);
    friend bool operator!=(const inf_int& lhs, const inf_int& rhs);
    friend bool operator>(const inf_int& lhs, const inf_int& rhs);
    friend bool operator<(const inf_int& lhs, const inf_int& rhs);
    friend bool operator>=(const inf_int& lhs, const inf_int& rhs);
    friend bool operator<=(const inf_int& lhs, const inf_int& rhs);

    // ==========================================
    // Arithmetic Operators
    // ==========================================
    friend inf_int operator+(const inf_int& lhs, const inf_int& rhs);
    friend inf_int operator-(const inf_int& lhs, const inf_int& rhs);
    friend inf_int operator*(const inf_int& lhs, const inf_int& rhs);
    friend inf_int operator/(const inf_int& lhs, const inf_int& rhs);
    friend inf_int operator%(const inf_int& lhs, const inf_int& rhs);

    // ==========================================
    // Compound Assignment Operators
    // ==========================================
    inf_int& operator+=(const inf_int& rhs);
    inf_int& operator-=(const inf_int& rhs);
    inf_int& operator*=(const inf_int& rhs);
    inf_int& operator/=(const inf_int& rhs);

    // ==========================================
    // Increment/Decrement Operators
    // ==========================================
    inf_int& operator++();                  // prefix increment (++i)
    inf_int operator++(int dummy);          // postfix increment (i++)
    inf_int& operator--();                  // prefix decrement (--i)
    inf_int operator--(int dummy);          // postfix decrement (i--)

    // ==========================================
    // Unary Operators
    // ==========================================
    inf_int operator-() const;              // unary minus (negation)
    inf_int operator+() const;              // unary plus

    // ==========================================
    // Stream Operators
    // ==========================================
    friend ostream& operator<<(ostream& out, const inf_int& num);
    friend istream& operator>>(istream& in, inf_int& num);
};

#endif
