#include "inf_int.h"

//===== Constructors =====
// 기본 생성자
inf_int::inf_int() {
  length = 1;
  digits = new char[1];
  digits[0] = '0';
  thesign = true;
}

// inf_int(int)
inf_int::inf_int(int n) {
  if (n == 0) {
    length = 1;
    digits = new char[1];
    digits[0] = '0';
    thesign = true;
    return;
  }

  // 부호 처리
  if (n < 0) {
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
inf_int::~inf_int() { delete[] digits; }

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

// ===== Stream operators =====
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

// ===== Comparison =====
// operator==
bool operator==(const inf_int& lhs, const inf_int& rhs) {
  // 자릿수가 다르면 바로 false
  if (lhs.length != rhs.length) return false;

  // 부호가 다를 경우
  if (lhs.thesign != rhs.thesign) {
    // 단, 양수 0과 음수 0은 동일한 값으로 간주 (예: +0 == -0)
    if (lhs.length == 1 && rhs.length == 1 && lhs.digits[0] == '0' &&
        rhs.digits[0] == '0')
      return true;  // case 0
    return false;
  }

  // 각 자릿수를 비교
  for (int i = 0; i < lhs.length; i++) {
    if (lhs.digits[i] != rhs.digits[i]) return false;  // 하나라도 다르면 false
  }

  // 자릿수와 부호가 모두 동일하면 true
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
  // 부호가 다를 경우: 음수가 항상 더 작음
  if (lhs.thesign != rhs.thesign) {
    return !lhs.thesign;  // 음수면 true
  }

  // 둘 다 양수일 경우
  if (lhs.thesign) {
    // 자릿수 비교: 자릿수가 더 작으면 값이 더 작음
    if (lhs.length != rhs.length) return lhs.length < rhs.length;

    // 자릿수가 같을 경우, 높은 자리부터 한 자리씩 비교
    for (int i = lhs.length - 1; i >= 0; i--) {
      if (lhs.digits[i] != rhs.digits[i]) {
        return lhs.digits[i] < rhs.digits[i];  // 작은 숫자가 있으면 true
      }
    }
    return false;  // 완전히 동일한 경우 false
  }

  // 둘 다 음수일 경우 (부호는 같지만 크기 판단이 반대)
  if (lhs.length != rhs.length) return lhs.length > rhs.length;
  for (int i = lhs.length - 1; i >= 0; i--) {
    if (lhs.digits[i] != rhs.digits[i]) {
      return lhs.digits[i] > rhs.digits[i];  // 절댓값이 큰 쪽이 실제로 더 작음
    }
  }
  return false;  // 완전히 동일한 경우 false
}
// operator>=
bool operator>=(const inf_int& lhs, const inf_int& rhs) {
  return !(lhs < rhs);  // a < b가 아니면 a >= b
}
// operator<=
bool operator<=(const inf_int& lhs, const inf_int& rhs) {
  return !(lhs > rhs);  // a > b가 아니면 a <= b
}
// abs_compare
int inf_int::abs_compare(const inf_int& lhs, const inf_int& rhs) {
  // 두 수의 자릿수를 비교 — 자릿수가 크면 절댓값이 더 큰 수
  if (lhs.length > rhs.length) return 1;
  if (lhs.length < rhs.length) return -1;

  // 자릿수가 같은 경우, 가장 높은 자리부터 한 자리씩 비교
  // digits는 역순 저장이므로 length-1부터 0까지 감소하면서 확인
  for (int i = lhs.length - 1; i >= 0; i--) {
    if (lhs.digits[i] > rhs.digits[i]) return 1;   // lhs 쪽 자리가 더 큼
    if (lhs.digits[i] < rhs.digits[i]) return -1;  // rhs 쪽 자리가 더 큼
  }

  return 0;  // 모든 자릿수가 같으면 절댓값이 동일함
}

// ===== unary arithmetic op =====
// operator-()
inf_int inf_int::operator-() const {
  inf_int result = *this;
  result.thesign = !thesign;  // 부호 반전
  return result;
}
// operator+()
inf_int inf_int::operator+() const {
  inf_int result = *this;
  return result;  // 부호 유지
}

// ===== Additive operations =====
// operator+
inf_int operator+(const inf_int& lhs, const inf_int& rhs) {
  // 두 inf_int 객체(lhs, rhs)의 덧셈을 수행하는 연산자 오버로딩 함수
  // 양수/음수 조합에 따라 일반 덧셈 또는 9의 보수 덧셈을 수행함

  // 둘 다 음수인 경우 → 절댓값 덧셈 후 부호를 음수로 설정
  if (!lhs.thesign && !rhs.thesign) {
    inf_int result;
    result = inf_int::abs_add(lhs, rhs);
    result.thesign = false;
    return result;
  }

  // 둘 다 양수인 경우 일반 덧셈 수행
  if (lhs.thesign && rhs.thesign) {
    unsigned int max_len = (lhs.length > rhs.length) ? lhs.length : rhs.length;
    char* temp = new char[max_len + 2];  // 결과 자릿수 + 캐리 대비 공간
    int carry = 0;
    unsigned int i;

    // 각 자리의 합 계산
    for (i = 0; i < max_len; i++) {
      int da = (i < lhs.length) ? lhs.digits[i] - '0' : 0;  // lhs 자리값
      int db = (i < rhs.length) ? rhs.digits[i] - '0' : 0;  // rhs 자리값
      int sum = da + db + carry;
      temp[i] = (sum % 10) + '0';  // 현재 자리 저장
      carry = sum / 10;            // 올림값 저장
    }

    // 마지막 캐리가 존재하면 추가
    if (carry) temp[i++] = carry + '0';
    temp[i] = '\0';

    // 결과 inf_int 객체 생성
    inf_int result;
    delete[] result.digits;
    result.length = i;
    result.thesign = true;
    result.digits = new char[i + 1];
    strcpy(result.digits, temp);

    // 임시 메모리 해제
    delete[] temp;
    return result;
  }

  // 부호가 다른 경우 → 9의 보수 덧셈 방식 사용
  unsigned int max_len = (lhs.length > rhs.length) ? lhs.length : rhs.length;
  char* temp = new char[max_len + 2];
  int carry = 0;
  unsigned int i;

  // a를 9의 보수로 변환 (음수인 경우에만)
  char* a_comp = new char[max_len];
  for (i = 0; i < max_len; i++) {
    int da = (i < lhs.length) ? lhs.digits[i] - '0' : 0;
    a_comp[i] = (!lhs.thesign ? (9 - da) : da) + '0';
  }

  // b를 9의 보수로 변환 (음수인 경우에만)
  char* b_comp = new char[max_len];
  for (i = 0; i < max_len; i++) {
    int db = (i < rhs.length) ? rhs.digits[i] - '0' : 0;
    b_comp[i] = (!rhs.thesign ? (9 - db) : db) + '0';
  }

  // 9의 보수 상태에서 덧셈 수행
  for (i = 0; i < max_len; i++) {
    int da = a_comp[i] - '0';
    int db = b_comp[i] - '0';
    int sum = da + db + carry;
    temp[i] = (sum % 10) + '0';
    carry = sum / 10;
  }

  // 결과 처리
  char* result_digits;
  bool result_sign;
  unsigned int result_len = max_len;

  if (carry != 0) {
    // End-around carry 발생 → 결과는 양수
    result_sign = true;
    carry = 1;

    // end-around carry 1을 다시 더해줌
    for (i = 0; i < max_len; i++) {
      int sum = (temp[i] - '0') + carry;
      temp[i] = (sum % 10) + '0';
      carry = sum / 10;
    }
    result_digits = temp;
  } else {
    // 캐리가 없으면 → 음수 결과
    result_sign = false;

    // 다시 9의 보수를 취해 음수 복원
    char* temp2 = new char[max_len + 1];
    for (i = 0; i < max_len; i++) {
      temp2[i] = (9 - (temp[i] - '0')) + '0';
    }
    temp2[max_len] = '\0';
    result_digits = temp2;
  }

  // 불필요한 앞자리 '0' 제거
  while (result_len > 1 && result_digits[result_len - 1] == '0') {
    result_len--;
  }

  // 최종 결과 객체 생성
  inf_int result;
  delete[] result.digits;
  result.length = result_len;
  result.thesign = result_sign;
  result.digits = new char[result_len + 1];
  for (i = 0; i < result_len; i++) {
    result.digits[i] = result_digits[i];
  }
  result.digits[result_len] = '\0';

  // 메모리 해제
  delete[] a_comp;
  delete[] b_comp;
  if (!result_sign) delete[] result_digits;  // temp2만 delete
  delete[] temp;

  return result;
}
// operator+=
inf_int& inf_int::operator+=(const inf_int& rhs) {
  *this = *this + rhs;
  return *this;
}
// operator++()
inf_int& inf_int::operator++() {
  *this = *this + inf_int(1);
  return *this;
}
// operator++(int)
inf_int inf_int::operator++(int dummy) {
  inf_int result = *this;
  *this = *this + inf_int(1);
  return result;
}
// operator-
inf_int operator-(const inf_int& lhs, const inf_int& rhs) {
  // rhs를 복사한 새로운 객체 생성
  inf_int neg_rhs = rhs;

  // 부호 반전 — rhs가 양수면 음수로, 음수면 양수로 변경
  neg_rhs.thesign = !rhs.thesign;

  // lhs + (-rhs) 연산 수행
  return lhs + neg_rhs;
}
// operator-=
inf_int& inf_int::operator-=(const inf_int& rhs) {
  *this = *this - rhs;
  return *this;
}
// operator--()
inf_int& inf_int::operator--() {
  *this = *this - inf_int(1);
  return *this;
}
// operator--(int)
inf_int inf_int::operator--(int dummy) {
  inf_int result = *this;
  *this = *this - inf_int(1);
  return result;
}
// abs_add
inf_int inf_int::abs_add(const inf_int& lhs, const inf_int& rhs) {
  // 전달받은 a, b를 복사하여 새로운 객체 A, B로 생성
  inf_int A = lhs;
  inf_int B = rhs;

  // 부호를 모두 양수(true)로 설정하여 절댓값 상태로 만듦
  A.thesign = true;
  B.thesign = true;

  return A + B;  // 절댓값 상태에서 덧셈 수행 → |a| + |b| 계산
}
// abs_subtract
inf_int inf_int::abs_subtract(const inf_int& lhs, const inf_int& rhs) {
  // 전달받은 lhs, rhs를 복사하여 새로운 객체 A, B로 생성
  inf_int A = lhs;
  inf_int B = rhs;

  // 부호를 모두 양수(true)로 설정하여 절댓값 상태로 만듦
  A.thesign = true;
  B.thesign = true;

  return A - B;  // 절댓값 상태에서 뺄셈 수행 → |lhs| - |rhs| 계산
}

// ===== Multiplicative operations =====
// operator*
inf_int operator*(const inf_int& lhs, const inf_int& rhs) {
  inf_int result;                           // return 할 객체 생성
  result.length = lhs.length + rhs.length;  // return할 객체의 최대길이
  result.digits = new char[result.length];  // digits 자리수 메모리 할당
  memset(result.digits, '0',
         result.length);  // digits 배열 모두 '0'으로 초기화
  result.thesign =
      (lhs.thesign == rhs.thesign);  // lhs와 rhs의 부호가 같으면 -> true
                                     // 그렇지 않으면 -> false
  for (int i = 0; i < lhs.length; i++) {
    int carry = 0;  // 자리올림 변수
    for (int j = 0; j < rhs.length; j++) {
      //'0'을 빼서 char형 숫자('0', '7') 을 실제 int형(0, 7) 로 변환
      // i,j 자리 곱셈 결과에 이전 누적값(result)과 자리올림(carry)을 더함
      int temp = (result.digits[i + j] - '0') +
                 (lhs.digits[i] - '0') * (rhs.digits[j] - '0') + carry;
      result.digits[i + j] =
          (temp % 10) + '0';  // temp의 나머지를 digits에 대입
      carry = temp / 10;      // temp의 몫을 다음에 더할 carry에 대입
      // 모든 j 루프(곱셈 자리) 처리가 끝난 후,
      // 여전히 carry(자리올림)가 남아 있다면 다음 자릿수(i + rhs.length)에
      // 더해줌. 예: 9 * 9 = 81 → 마지막 자리 계산 후 carry = 8 남음 → 다음
      // 자리로 올림. (result[i + rhs.length]이 배열 범위 내일 때만 수행)
      if (carry > 0 && j + 1 == rhs.length &&
          (i + rhs.length) < result.length) {
        result.digits[i + rhs.length] =
            ((result.digits[i + rhs.length] - '0') + carry) + '0';
      }
    }
  }

  // memset에서 모든 배열에 '0'을 대입하였기에 쓰지않은 '0' 문자열 제거
  // length를 줄이는 식으로 문자열을 제거함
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
inf_int operator/(const inf_int& lhs, const inf_int& rhs) {
  if (rhs == inf_int(0)) {
    throw std::runtime_error("Divisor is zero");
  }

  inf_int result;
  result.thesign = (lhs.thesign == rhs.thesign);  // 피제수와 제수 부호 비교
                                                  // (같으면 +, 다르면 -)
  int dividend = 0;
  int divisor = 0;
  int quotient = 0;

  // '0'을 빼서 문자형 숫자를 정수로 변환하고,
  // 10을 곱해 자릿수를 한 자리 올린 뒤 현재 자리수를 더함
  for (int i = rhs.length - 1; i >= 0; i--) {
    divisor = divisor * 10 + (rhs.digits[i] - '0');
  }

  for (int i = lhs.length - 1; i >= 0; i--) {
    int count = 0;  // dividend - divisor을 몇 번 했는지 체크하는 변수
    dividend = dividend * 10 + (lhs.digits[i] - '0');
    if (dividend >= divisor) {
      while (dividend >= divisor) {
        count++;
        dividend = dividend - divisor;
      }
    }
    // 현재까지의 몫을 10배 하여 자릿수를 한 자리 높임
    // (다음 자리 계산을 위한 shift)
    if (lhs.length > 0) {
      quotient = quotient * 10 + count;
    }
  }

  // quotient가 0이면 자리수는 1로 처리,
  // 그렇지 않으면 log10(quotient)로 자릿수 계산 (예: 1234 → log10=3.x →
  // 4자리)
  result.length = (quotient == 0) ? 1 : static_cast<int>(log10(quotient)) + 1;
  result.digits = new char[result.length];  // digits 자리수 메모리 할당
  memset(result.digits, '0',
         result.length);  // digits 배열 모두 '0'으로 초기화
  for (int i = result.length - 1; i >= 0; i--) {
    // quotient를 10^i로 나눈 몫을 현재 자리의 숫자로 변환하여 저장
    // (큰 자리부터 차례로 '0'을 더해 문자형 숫자로 변환)
    result.digits[i] = quotient / pow(10, i) + '0';

    // 방금 구한 자리의 값을 quotient에서 빼서, 다음 자리 계산 준비
    // (예: 1234 → 1000자리 '1' 저장 후 234로 갱신)
    quotient = quotient - (result.digits[i] - '0') * pow(10, i);
  }

  return result;
}
// operator/=
inf_int& inf_int::operator/=(const inf_int& rhs) {
  *this = *this / rhs;
  return *this;
}
// operator%
inf_int operator%(const inf_int& lhs, const inf_int& rhs) {
  if (rhs == inf_int(0)) {
    throw std::runtime_error("Divisor is zero");
  }

  inf_int result;
  result.thesign = lhs.thesign;  // 나머지는 피제수의 부호를 항상 따름
  int dividend = 0;
  int divisor = 0;
  // '0'을 빼서 문자형 숫자를 정수로 변환하고,
  // 10을 곱해 자릿수를 한 자리 올린 뒤 현재 자리수를 더함
  for (int i = rhs.length - 1; i >= 0; i--) {
    divisor = divisor * 10 + (rhs.digits[i] - '0');
  }

  for (int i = lhs.length - 1; i >= 0; i--) {
    int count = 0;  // dividend - divisor을 몇 번 했는지 체크하는 변수
    dividend = dividend * 10 + (lhs.digits[i] - '0');
    if (dividend >= divisor) {
      while (dividend >= divisor) {
        dividend = dividend - divisor;
      }
    }
  }

  int remainder = dividend;
  // remainder가 0이면 자리수는 1로 처리,
  // 그렇지 않으면 log10(remainder)로 자릿수 계산 (예: 1234 → log10=3.x →
  // 4자리)
  result.length = (remainder == 0) ? 1 : static_cast<int>(log10(remainder)) + 1;
  result.digits = new char[result.length];  // digits 자리수 메모리 할당
  memset(result.digits, '0',
         result.length);  // digits 배열 모두 '0'으로 초기화
  for (int i = result.length - 1; i >= 0; i--) {
    // remainder를 10^i로 나눈 몫을 현재 자리의 숫자로 변환하여 저장
    // (큰 자리부터 차례로 '0'을 더해 문자형 숫자로 변환)
    result.digits[i] = remainder / pow(10, i) + '0';

    // 방금 구한 자리의 값을 remainder에서 빼서, 다음 자리 계산 준비
    // (예: 1234 → 1000자리 '1' 저장 후 234로 갱신)
    remainder = remainder - (result.digits[i] - '0') * pow(10, i);
  }

  return result;
}