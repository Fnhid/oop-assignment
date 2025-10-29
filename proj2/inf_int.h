#ifndef _INF_INT_H_
#define _INF_INT_H_

#define V_VANILLA
#define V_CAPACITY
#define V_SBO
#define V_FULL
#define _CRT_SECURE_NO_WARNINGS

#include <math.h>

#include <cmath>
#include <cstring>
#include <iostream>
#include <stdexcept>
using namespace std;

class inf_int {
 private:
  char* digits;
  unsigned int length;
  bool thesign;

 public:
  // Constructors & Destructor
  inf_int();
  inf_int(int n);
  inf_int(const char* str);
  inf_int(const inf_int& other);
  ~inf_int();

  // Assignment Operator
  inf_int& operator=(const inf_int& rhs);

  // Stream Operators
  friend ostream& operator<<(ostream& out, const inf_int& num);
  friend istream& operator>>(istream& in, inf_int& num);
  //
  // // Comparison Operators
  friend bool operator==(const inf_int& lhs, const inf_int& rhs);
  friend bool operator!=(const inf_int& lhs, const inf_int& rhs);
  friend bool operator>(const inf_int& lhs, const inf_int& rhs);
  friend bool operator<(const inf_int& lhs, const inf_int& rhs);
  friend bool operator>=(const inf_int& lhs, const inf_int& rhs);
  friend bool operator<=(const inf_int& lhs, const inf_int& rhs);
  //
  // // Arithmetic Operators
  friend inf_int operator+(const inf_int& lhs, const inf_int& rhs);
  friend inf_int operator-(const inf_int& lhs, const inf_int& rhs);
  friend inf_int operator*(const inf_int& lhs, const inf_int& rhs);
  friend inf_int operator/(const inf_int& lhs, const inf_int& rhs);
  friend inf_int operator%(const inf_int& lhs, const inf_int& rhs);
  //
  // // Compound Assignment Operators
  inf_int& operator+=(const inf_int& rhs);
  inf_int& operator-=(const inf_int& rhs);
  inf_int& operator*=(const inf_int& rhs);
  inf_int& operator/=(const inf_int& rhs);

  // // Increment/Decrement Operators
  inf_int& operator++();
  inf_int operator++(int dummy);
  inf_int& operator--();
  inf_int operator--(int dummy);
  //
  // // Unary Operators
  inf_int operator-() const;
  inf_int operator+() const;
  static inf_int abs_add(const inf_int& a, const inf_int& b);
  static inf_int abs_subtract(const inf_int& a, const inf_int& b);
  static int abs_compare(const inf_int& a, const inf_int& b);
};

#endif
