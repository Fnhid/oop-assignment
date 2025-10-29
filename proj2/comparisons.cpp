// ==== comparison ====
// operator==
bool operator==(const inf_int& lhs, const inf_int& rhs) {
  if (lhs.length != rhs.length) return false;
  if (lhs.thesign != rhs.thesign) return false;
  for (int i = 0; i < lhs.length; i++) {
    if (lhs.digits[i] != rhs.digits[i]) return false;
  }

  return true;
}
// operator!=
bool operator!=(const inf_int& lhs, const inf_int& rhs) {
  return !(lhs == rhs);
}

// operator>
bool operator>(const inf_int& lhs, const inf_int& rhs) {
  return rhs < lhs;  // 반대로 비교
}

// operator<

bool operator<(const inf_int& lhs, const inf_int& rhs) {
  if (lhs.thesign != rhs.thesign) {
    return !lhs.thesign;  // 음수면 true
  }

  if (lhs.thesign) {
    if (lhs.length != rhs.length) return lhs.length < rhs.length;
    for (int i = lhs.length - 1; i >= 0; i--) {
      if (lhs.digits[i] != rhs.digits[i]) {
        return lhs.digits[i] < rhs.digits[i];
      }
    }
    return false;
  }

  if (lhs.length != rhs.length) return lhs.length > rhs.length;
  for (int i = lhs.length - 1; i >= 0; i--) {
    if (lhs.digits[i] != rhs.digits[i]) {
      return lhs.digits[i] > rhs.digits[i];
    }
  }
  return false;
}

// operator>=
bool operator>=(const inf_int& lhs, const inf_int& rhs) {
  return !(lhs < rhs);  // a < b가 아니면 a >= b
}

// operator<=
bool operator<=(const inf_int& lhs, const inf_int& rhs) {
  return !(lhs > rhs);  // a > b가 아니면 a <= b
}

// ==== unary arithmetic op ====
// operator-()
inf_int inf_int::operator-() const {
  inf_int result = *this;
  result.thesign = !thesign;  // 부호 반전
  return result;
}

// operator+()
inf_int inf_int::operator+() const{
  inf_int result = *this;
  return result;  // 부호 유지
}
