#include "inf_int.h"

#include <math.h>

#include <stdexcept>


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
    return;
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
// ===== addition =====

// operator--()
// operator--(int)

inf_int operator+(const inf_int& a, const inf_int& b) {
  // 🔹 Case 1: 둘 다 양수 → 일반 덧셈
  if (a.thesign && b.thesign) {
    unsigned int max_len = (a.length > b.length) ? a.length : b.length;
    char* temp = new char[max_len + 2];
    int carry = 0;
    unsigned int i;

    for (i = 0; i < max_len; i++) {
      int da = (i < a.length) ? a.digits[i] - '0' : 0;
      int db = (i < b.length) ? b.digits[i] - '0' : 0;
      int sum = da + db + carry;
      temp[i] = (sum % 10) + '0';
      carry = sum / 10;
    }
    if (carry) temp[i++] = carry + '0';
    temp[i] = '\0';

    inf_int result;
    delete[] result.digits;
    result.length = i;
    result.thesign = true;
    result.digits = new char[i + 1];
    strcpy(result.digits, temp);
    delete[] temp;
    return result;
  }

  // 🔹 Case 2: 음수 포함 → 9의 보수 방식
  unsigned int max_len = (a.length > b.length) ? a.length : b.length;
  char* temp = new char[max_len + 2];
  int carry = 0;
  unsigned int i;

  // 1. a를 9의 보수로 변환 (필요시)
  char* a_comp = new char[max_len];
  for(i = 0; i < max_len; i++){
    int da = (i < a.length) ? a.digits[i] - '0' : 0;
    a_comp[i] = (!a.thesign ? (9 - da) : da) + '0';
  }

  // 2. b를 9의 보수로 변환 (필요시)
  char* b_comp = new char[max_len];
  for(i = 0; i < max_len; i++){
    int db = (i < b.length) ? b.digits[i] - '0' : 0;
    b_comp[i] = (!b.thesign ? (9 - db) : db) + '0';
  }

  // 3. 덧셈 수행
  for (i = 0; i < max_len; i++) {
    int da = a_comp[i] - '0';
    int db = b_comp[i] - '0';
    int sum = da + db + carry;
    temp[i] = (sum % 10) + '0';
    carry = sum / 10;
  }

  // 4. 결과 처리
  char* result_digits;
  bool result_sign;
  unsigned int result_len = max_len;

  if(carry != 0){
    // End-around carry 발생 → 양수
    result_sign = true;
    carry = 1;
    for(i = 0; i < max_len; i++){
      int sum = (temp[i] - '0') + carry;
      temp[i] = (sum % 10) + '0';
      carry = sum / 10;
    }
    result_digits = temp;
  }
  else{
    // 음수 결과: 9의 보수 복원
    result_sign = false;
    char* temp2 = new char[max_len + 1];
    for(i = 0; i < max_len; i++){
      temp2[i] = (9 - (temp[i] - '0')) + '0';
    }
    temp2[max_len] = '\0';
    result_digits = temp2;
  }

  // 5. 앞의 0 제거
  while (result_len > 1 && result_digits[result_len - 1] == '0') {
    result_len--;
  }

  // 6. 결과 생성
  inf_int result;
  delete[] result.digits;
  result.length = result_len;
  result.thesign = result_sign;
  result.digits = new char[result_len + 1];
  for(i = 0; i < result_len; i++){
    result.digits[i] = result_digits[i];
  }
  result.digits[result_len] = '\0';

  // 메모리 해제
  delete[] a_comp;
  delete[] b_comp;
  if(!result_sign) delete[] result_digits;  // temp2만 delete
  delete[] temp;

  return result;
}


inf_int& inf_int::operator+=(const inf_int &n){
  *this = *this + n;
  return *this;
}

inf_int& inf_int::operator++(){
  inf_int A(1);
  *this = *this + A;
  return *this;
}

inf_int inf_int::operator++(int dummy){
  inf_int A = *this;
  ++(A);
  return A;
}


inf_int operator-(const inf_int& a, const inf_int&b){
  inf_int neg_b = b;
  neg_b.thesign = !b.thesign;

  return a + neg_b;

}

inf_int& inf_int::operator-=(const inf_int& rhs){
  *this = *this - rhs;
  return *this;
}

inf_int& inf_int::operator--(){
  inf_int A(1);
  *this = *this - A;
  return *this;
}

inf_int inf_int::operator--(int dummy){
  inf_int A = *this;
  --(A);
  return A;
}


inf_int inf_int::abs_add(const inf_int& a, const inf_int& b){
  inf_int A = a;
  inf_int B = b;
  A.thesign = true;
  B.thesign = true;
  return A + B;
}
inf_int inf_int::abs_subtract(const inf_int& a, const inf_int& b){
  inf_int A = a;
  inf_int B = b;
  A.thesign = true;
  B.thesign = true;
  return A - B;
}
int inf_int::abs_compare(const inf_int& a, const inf_int& b){
  if(a.length > b.length) return 1;
  if(a.length < b.length) return -1;
  for(int i = a.length -1; i>=0; i--){
    if(a.digits[i] > b.digits[i])
      return 1;
    if(a.digits[i] < b.digits[i])
      return -1;
  }
  return 0;
}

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
