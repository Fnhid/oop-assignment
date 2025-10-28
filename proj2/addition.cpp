// ===== addition =====
// operator+
// operator-
// operator+=
// operator-=

// operator++()
inf_int& inf_int::operator++() {
  *this = *this + inf_int(1);
  return *this;  // ++a
}
// operator++(int)
inf_int inf_int::operator++(int dummy) {
  inf_int result = *this;
  *this = *this + inf_int(1);
  return result;  // a++
}
// operator--()
inf_int& inf_int::operator--() {
  *this = *this - inf_int(1);
  return *this;  // --a
}
// operator--(int)
inf_int inf_int::operator--(int dummy) {
  inf_int result = *this;
  *this = *this - inf_int(1);
  return *this;  // a--
}
// static abs_add()
// static abs_subtract()
// static abs_compare()