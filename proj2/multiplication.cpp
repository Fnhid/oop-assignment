// ===== multiplication =====

// operator*
friend inf_int inf_int::operator*(const inf_int& lhs, const inf_int& rhs) {
  inf_int result;
  result.length = lhs.length + rhs.length;
  result.digits = new char[result.length];
  memset(result.digits, 0, result.length);
  result.thesign = (lhs.thesign == rhs.thesign);

  // 자리수 곱셈
  for (unsigned int i = 0; i < lhs.length; i++) {
    int carry;
    for (unsigned int j = 0; j < rhs.length; j++) {
      int temp = (result.digits[i + j] - '0') +
                 (lhs.digits[i] - '0') * (rhs.digits[j] - '0') + carry;
      result.digits[i + j] = (temp % 10) + '0';
      carry = temp / 10;
      if (carry > 0) {
        result.digits[i + rhs.length] += carry;
      }
    }
  }

  // 맨 뒤의 불필요한 0 제거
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

// operator/
friend inf_int inf_int::operator/(const inf_int& lhs, const inf_int& rhs) {
  inf_int result;
  int dividend;
  int divisor;
}

// operator%
friend inf_int inf_int::operator%(const inf_int& lhs, const inf_int& rhs) {}
