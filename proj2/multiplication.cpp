#include <math.h>

#include <stdexcept>

#include "inf_int.h"
// operator*
inf_int operator*(const inf_int& lhs, const inf_int& rhs) {
  inf_int result;
  result.length = lhs.length + rhs.length;
  result.digits = new char[result.length];
  memset(result.digits, '0', result.length);
  result.thesign = (lhs.thesign == rhs.thesign);

  for (unsigned int i = 0; i < lhs.length; i++) {
    int carry = 0;
    for (unsigned int j = 0; j < rhs.length; j++) {
      int temp = (result.digits[i + j] - '0') +
                 (lhs.digits[i] - '0') * (rhs.digits[j] - '0') + carry;
      result.digits[i + j] = (temp % 10) + '0';
      carry = temp / 10;
      // carry가 남았을 때 마지막 위치 확인
      if (carry > 0 && (i + rhs.length) < result.length) {
        result.digits[i + rhs.length] =
            ((result.digits[i + rhs.length] - '0') + carry) + '0';
      }
    }
  }

  while (result.length > 1 && result.digits[result.length - 1] == '0') {
    result.length--;
  }

  return result;
}

// operator*=
inf_int& inf_int::operator*=(const inf_int& rhs) {
  *this = *this * rhs;
  return *this;
}

inf_int operator/(const inf_int& lhs, const inf_int& rhs) {
  if (rhs == inf_int(0)) {
    throw std::runtime_error("Divisor is zero");
  }

  inf_int result;
  inf_int current;
  result.length = lhs.length;
  result.digits = new char[result.length];
  memset(result.digits, '0', result.length);
  result.thesign = (lhs.thesign == rhs.thesign);

  inf_int absLhs = lhs;
  inf_int absRhs = rhs;
  absLhs.thesign = true;
  absRhs.thesign = true;

  for (int i = lhs.length - 1; i >= 0; i--) {
    current = current * inf_int(10) + inf_int(lhs.digits[i] - '0');

    int count = 0;
    while (current >= absRhs) {
      current = current - absRhs;
      count++;
    }
    result.digits[i] = count + '0';
  }

  while (result.length > 1 && result.digits[result.length - 1] == '0') {
    result.length--;
  }

  result.thesign = (lhs.thesign == rhs.thesign);
  return result;
}

inf_int& inf_int::operator/=(const inf_int& rhs) {
  *this = *this / rhs;
  return *this;
}

// operator%
inf_int operator%(const inf_int& lhs, const inf_int& rhs) {
  if (rhs == inf_int(0)) {
    throw std::runtime_error("Divisor is zero");
  }

  inf_int current;
  inf_int result;

  inf_int absLhs = lhs;
  inf_int absRhs = rhs;
  absLhs.thesign = true;
  absRhs.thesign = true;

  for (int i = lhs.length - 1; i >= 0; i--) {
    current = current * inf_int(10) + inf_int(lhs.digits[i] - '0');

    int count = 0;
    while (current >= absRhs) {
      current = current - absRhs;
      count++;
    }
    result.digits[i] = count + '0';  // quotient (사실 %에서는 필요 없음)
  }

  while (current.length > 1 && current.digits[current.length - 1] == '0') {
    current.length--;
  }

  current.thesign = lhs.thesign;

  return current;
}
