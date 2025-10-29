#include <math.h>

#include <cmath>
#include <stdexcept>

#include "inf_int.h"
// operator*
inf_int operator*(const inf_int& lhs, const inf_int& rhs) {
  inf_int result;                             // return 할 객체 생성
  result.length = lhs.length + rhs.length;    // return할 객체의 최대길이
  result.digits = new char[result.length];    // digits 자리수 메모리 할당
  memset(result.digits, '0', result.length);  // digits 배열 모두 '0'으로 초기화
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
    if (dividend > divisor) {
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
  // 그렇지 않으면 log10(quotient)로 자릿수 계산 (예: 1234 → log10=3.x → 4자리)
  result.length = (quotient == 0) ? 1 : static_cast<int>(log10(quotient)) + 1;
  result.digits = new char[result.length];    // digits 자리수 메모리 할당
  memset(result.digits, '0', result.length);  // digits 배열 모두 '0'으로 초기화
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
    if (dividend > divisor) {
      while (dividend >= divisor) {
        dividend = dividend - divisor;
      }
    }
  }

  int remainder = dividend;
  // remainder가 0이면 자리수는 1로 처리,
  // 그렇지 않으면 log10(remainder)로 자릿수 계산 (예: 1234 → log10=3.x → 4자리)
  result.length = (remainder == 0) ? 1 : static_cast<int>(log10(remainder)) + 1;
  result.digits = new char[result.length];    // digits 자리수 메모리 할당
  memset(result.digits, '0', result.length);  // digits 배열 모두 '0'으로 초기화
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