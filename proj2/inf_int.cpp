#include "inf_int.h"


//====== Constructors =====

// 기본 생성자
inf_int::inf_int() {
  length = 1;
  digits = new char[1];
  digits[0] = '0';
  thesign = true;
}

// inf_int(int)
inf_int::inf_int(int n) {
  if (n==0) {
    length = 1;
    digits = new char[1];
    digits[0] = '0';
    thesign = true;
    return;  // ← 추가!
  }

  // 부호 처리
  if (n<0) {
    thesign = false;
    n = -n;
  } else {
    thesign = true;
  }

  // 자리수 처리
  int temp = n;
  length = 0;
  while (temp > 0) {
    length++;
    temp /= 10;
  }

  // 저장
  digits = new char[length];
  for (unsigned int i = 0; i < length; i++) {
    digits[i] = '0' + (n % 10);
    n /= 10;
  }
}

// inf_int(const char*)
inf_int::inf_int(const char* str) {
  // 부호 확인
  int start = 0;
  if (str[0] == '-') {
    thesign = false;
    start = 1;
  } else if (str[0] == '+') {
    thesign = true;
    start = 1;
  } else {
    thesign = true;
  }

  // 길이 계산
  int len = strlen(str) - start;

  // 앞자리 0 제거
  while (len > 1 && str[start] == '0') {
    start++;
    len--;
  }

  // 길이 설정
  length = len;
  digits = new char[length];

  // 역순으로 저장 (예: "1234" -> "4321")
  for (unsigned int i = 0; i < length; i++) {
    digits[i] = str[start + length - 1 - i];
  }
}

// 복사 생성자 (deep copy)
inf_int::inf_int(const inf_int& other) {
  length = other.length;
  thesign = other.thesign;
  digits = new char[length];

  // 배열 복사
  for (unsigned int i = 0; i < length; i++) {
    digits[i] = other.digits[i];
  }
}

// 소멸자
inf_int::~inf_int() {
  delete[] digits;
}

// 대입 연산자
inf_int& inf_int::operator=(const inf_int& rhs) {
  // 자기 대입 확인
  if (this == &rhs) {
    return *this;
  }

  // 기존 메모리 해제
  delete[] digits;

  // 복사
  length = rhs.length;
  thesign = rhs.thesign;
  digits = new char[length];

  for (unsigned int i = 0; i < length; i++) {
    digits[i] = rhs.digits[i];
  }

  return *this;
}

// ===== Stream Operators =====

// operator<< (출력)
ostream& operator<<(ostream& out, const inf_int& num) {
  // 부호
  if (!num.thesign && !(num.length == 1 && num.digits[0] == '0')) {
    out << '-';
  }

  for (int i = num.length - 1; i >= 0; i--) {
    out << num.digits[i];
  }

  return out;
}

// operator>> (입력)
istream& operator>>(istream& in, inf_int& num) {
  string input;
  in >> input;

  delete[] num.digits;

  int start = 0;
  if (input[0] == '-') {
    num.thesign = false;
    start = 1;
  } else if (input[0] == '+') {
    num.thesign = true;
    start = 1;
  } else {
    num.thesign = true;
  }

  // 앞자리 0 제거
  while (start < static_cast<int>(input.length()) - 1 && input[start] == '0') {
    start++;
  }

  // 길이 설정
  num.length = input.length() - start;
  num.digits = new char[num.length];

  // 역순 저장
  for (unsigned int i = 0; i < num.length; i++) {
    num.digits[i] = input[start + num.length - 1 - i];
  }

  return in;
}
// ==== comparison ====
// operator==
// operator!=
// operator>
// operator<
// operator>=
// operator<=

// ==== unary arithmetic op ====
// operator-()
// operator+()// ===== addition =====
// operator+
// operator-
// operator+=
// operator-=

// operator++()
// operator++(int)
// operator--()
// operator--(int)

// static abs_add()
// static abs_subtract()
// static abs_compare()// ===== multiplication =====

// operator*
// operator*=
// operator/
// operator%

