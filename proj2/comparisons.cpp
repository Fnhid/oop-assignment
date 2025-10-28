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
// operator<
// operator>=
// operator<=

// ==== unary arithmetic op ====
// operator-()
// operator+()