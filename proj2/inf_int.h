//
// Created by 차유현 on 25. 10. 25.
//
#ifndef _INF_INT_H_
#define _INF_INT_H_

#include <iostream>
using namespace std;

class inf_int
{
private:
    char* digits;  // You may modify this to "string digits;" if you want.
    unsigned int length;
    bool thesign;   // true if positive , false if negative.
    // ex) 15311111111111111 -> digits="11111111111111351", length=17, thesign=true;
    // ex) -12345555555555 -> digits="55555555554321", length=14, thesign=false
    // you may insert additional private members here.

public:
    // ==========================================
    // Constructors & Destructor (Team Member 1)
    // ==========================================
    inf_int();               // assign 0 as a default value
    inf_int(int);
    inf_int(const char*);
    inf_int(const inf_int&); // copy constructor
    ~inf_int();              // destructor

    // ==========================================
    // Assignment Operator (Team Member 1)
    // ==========================================
    inf_int& operator=(const inf_int&); // assignment operator

    // ==========================================
    // Comparison Operators (Team Member 2)
    // ==========================================
    friend bool operator==(const inf_int&, const inf_int&);
    friend bool operator!=(const inf_int&, const inf_int&);
    friend bool operator>(const inf_int&, const inf_int&);
    friend bool operator<(const inf_int&, const inf_int&);
    friend bool operator>=(const inf_int&, const inf_int&);  // ADDITIONAL
    friend bool operator<=(const inf_int&, const inf_int&);  // ADDITIONAL

    // ==========================================
    // Arithmetic Operators (Team Member 3 & 4)
    // ==========================================
    friend inf_int operator+(const inf_int&, const inf_int&);
    friend inf_int operator-(const inf_int&, const inf_int&);
    friend inf_int operator*(const inf_int&, const inf_int&);
    friend inf_int operator/(const inf_int&, const inf_int&);  // ADDITIONAL (optional)
    friend inf_int operator%(const inf_int&, const inf_int&);  // ADDITIONAL (optional)

    // ==========================================
    // Compound Assignment Operators (Team Member 3 & 4)
    // ==========================================
    inf_int& operator+=(const inf_int&);  // ADDITIONAL
    inf_int& operator-=(const inf_int&);  // ADDITIONAL
    inf_int& operator*=(const inf_int&);  // ADDITIONAL
    inf_int& operator/=(const inf_int&);  // ADDITIONAL (optional)

    // ==========================================
    // Increment/Decrement Operators (Team Member 3)
    // ==========================================
    inf_int& operator++();      // prefix increment (++i)   ADDITIONAL
    inf_int operator++(int);    // postfix increment (i++)  ADDITIONAL
    inf_int& operator--();      // prefix decrement (--i)   ADDITIONAL
    inf_int operator--(int);    // postfix decrement (i--)  ADDITIONAL

    // ==========================================
    // Unary Operators (Team Member 2)
    // ==========================================
    inf_int operator-() const;  // unary minus (negation)   ADDITIONAL
    inf_int operator+() const;  // unary plus               ADDITIONAL

    // ==========================================
    // Stream Operators (Team Member 1 & 2)
    // ==========================================
    friend ostream& operator<<(ostream&, const inf_int&);
    friend istream& operator>>(istream&, inf_int&);  // ADDITIONAL
};

#endif
