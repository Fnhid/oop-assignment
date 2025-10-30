#include <iostream>

#include "inf_int.h"
using namespace std;

int main() {
  int passed = 0, failed = 0;

  cout << "========================================" << endl;
  cout << "inf_int Test Program" << endl;
  cout << "========================================\n" << endl;

  // 생성자
  cout << "=== Constructors ===" << endl;
  {
    inf_int zero;
    inf_int a(12345);
    inf_int b(-9999);

    cout << "zero = " << zero << endl;
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;

    if (zero == inf_int(0) && a == inf_int(12345) && b == inf_int(-9999)) {
      cout << "OK\n" << endl;
      passed++;
    } else {
      cout << "FAIL\n" << endl;
      failed++;
    }
  }

  // leading zero
  {
    inf_int test1("00000123");
    inf_int test2("123");
    cout << "Leading zeros: \"00000123\" == \"123\"? ";
    if (test1 == test2) {
      cout << "yes\n" << endl;
      passed++;
    } else {
      cout << "no (FAIL)\n" << endl;
      failed++;
    }
  }

  // 복사 & 대입
  cout << "=== Copy & Assignment ===" << endl;
  {
    inf_int original(12345);
    inf_int copied(original);
    inf_int assigned;
    assigned = original;

    cout << "original: " << original << endl;
    cout << "copied: " << copied << endl;
    cout << "assigned: " << assigned << endl;

    bool ok = (original == copied && copied == assigned);

    // self assignment
    original = original;
    ok = ok && (original == inf_int(12345));

    if (ok) {
      cout << "OK\n" << endl;
      passed++;
    } else {
      cout << "FAIL\n" << endl;
      failed++;
    }
  }

  // 비교
  cout << "=== Comparisons ===" << endl;
  {
    inf_int a(100), b(200), c(100);
    inf_int neg1(-50), neg2(-100);

    bool ok = true;

    if (!(a == c) || (a == b)) {
      cout << "FAIL: ==" << endl;
      ok = false;
    }

    if (!(a != b) || (a != c)) {
      cout << "FAIL: !=" << endl;
      ok = false;
    }

    if (!(b > a) || !(a < b)) {
      cout << "FAIL: > or <" << endl;
      ok = false;
    }

    if (!(a >= c) || !(a <= c)) {
      cout << "FAIL: >= or <=" << endl;
      ok = false;
    }

    if (!(neg1 > neg2)) {
      cout << "FAIL: negative comparison" << endl;
      ok = false;
    }

    if (ok) {
      cout << "OK\n" << endl;
      passed++;
    } else {
      failed++;
      cout << endl;
    }
  }

  // 덧셈
  cout << "=== Addition ===" << endl;
  {
    bool ok = true;

    inf_int r1 = inf_int(123) + inf_int(456);
    cout << "123 + 456 = " << r1;
    if (r1 == inf_int(579)) {
      cout << " OK" << endl;
    } else {
      cout << " FAIL (expected 579)" << endl;
      ok = false;
    }

    inf_int r2 = inf_int(100) + inf_int(-30);
    cout << "100 + (-30) = " << r2;
    if (r2 == inf_int(70)) {
      cout << " OK" << endl;
    } else {
      cout << " FAIL (expected 70)" << endl;
      ok = false;
    }

    inf_int r3 = inf_int(-100) + inf_int(-200);
    cout << "(-100) + (-200) = " << r3;
    if (r3 == inf_int(-300)) {
      cout << " OK" << endl;
    } else {
      cout << " FAIL (expected -300)" << endl;
      ok = false;
    }

    if (inf_int(999) + inf_int(0) != inf_int(999)) {
      cout << "FAIL: +0" << endl;
      ok = false;
    }

    inf_int r5 = inf_int(777) + inf_int(-777);
    cout << "777 + (-777) = " << r5;
    if (r5 == inf_int(0)) {
      cout << " OK" << endl;
    } else {
      cout << " FAIL (expected 0)" << endl;
      ok = false;
    }

    inf_int r6 = inf_int("99999999999999999999") + inf_int("1");
    cout << "99999999999999999999 + 1 = " << r6 << endl;
    if (r6 != inf_int("100000000000000000000")) {
      cout << "FAIL: carry" << endl;
      ok = false;
    }

    if (ok) {
      passed++;
      cout << endl;
    } else {
      failed++;
      cout << endl;
    }
  }

  // 뺄셈
  cout << "=== Subtraction ===" << endl;
  {
    bool ok = true;

    inf_int r1 = inf_int(456) - inf_int(123);
    cout << "456 - 123 = " << r1;
    if (r1 == inf_int(333)) {
      cout << " OK" << endl;
    } else {
      cout << " FAIL (expected 333)" << endl;
      ok = false;
    }

    inf_int r2 = inf_int(100) - inf_int(-30);
    cout << "100 - (-30) = " << r2;
    if (r2 == inf_int(130)) {
      cout << " OK" << endl;
    } else {
      cout << " FAIL (expected 130)" << endl;
      ok = false;
    }

    if (inf_int(999) - inf_int(999) != inf_int(0)) {
      cout << "FAIL: same number" << endl;
      ok = false;
    }

    inf_int r4 =
        inf_int(345) -
        inf_int("1111111111111111111111111111111111111111111111111111");
    cout << "Project: 345 - 1111...1111" << endl;
    cout << "= " << r4 << endl;

    if (ok) {
      passed++;
      cout << endl;
    } else {
      failed++;
      cout << endl;
    }
  }

  // 곱셈
  cout << "=== Multiplication ===" << endl;
  {
    bool ok = true;

    inf_int r1 = inf_int(123) * inf_int(456);
    cout << "123 * 456 = " << r1;
    if (r1 == inf_int(56088)) {
      cout << " OK" << endl;
    } else {
      cout << " FAIL (expected 56088)" << endl;
      ok = false;
    }

    inf_int r2 = inf_int(100) * inf_int(-30);
    inf_int r3 = inf_int(-100) * inf_int(30);
    inf_int r4 = inf_int(-100) * inf_int(-30);

    if (r2 != inf_int(-3000) || r3 != inf_int(-3000) || r4 != inf_int(3000)) {
      cout << "FAIL: signs" << endl;
      ok = false;
    }

    if (inf_int(999999) * inf_int(0) != inf_int(0)) {
      cout << "FAIL: *0" << endl;
      ok = false;
    }

    if (inf_int(-777) * inf_int(1) != inf_int(-777)) {
      cout << "FAIL: *1" << endl;
      ok = false;
    }

    inf_int r7 = inf_int("333333333333333333333333") * inf_int(73755);
    cout << "Project: 333333...333 * 73755" << endl;
    cout << "= " << r7 << endl;

    if (ok) {
      passed++;
      cout << endl;
    } else {
      failed++;
      cout << endl;
    }
  }

  // 나눗셈
  cout << "=== Division ===" << endl;
  {
    bool ok = true;

    inf_int r1 = inf_int(456) / inf_int(123);
    cout << "456 / 123 = " << r1;
    if (r1 == inf_int(3)) {
      cout << " OK" << endl;
    } else {
      cout << " FAIL (expected 3)" << endl;
      ok = false;
    }

    inf_int r2 = inf_int(100) / inf_int(3);
    cout << "100 / 3 = " << r2;
    if (r2 == inf_int(33)) {
      cout << " OK" << endl;
    } else {
      cout << " FAIL (expected 33)" << endl;
      ok = false;
    }

    inf_int r3 = inf_int(100) / inf_int(-30);
    inf_int r4 = inf_int(-100) / inf_int(30);
    if (r3 != inf_int(-3) || r4 != inf_int(-3)) {
      cout << "FAIL: signs" << endl;
      ok = false;
    }

    if (inf_int(777) / inf_int(777) != inf_int(1)) {
      cout << "FAIL: n/n (expected 1)" << endl;
      ok = false;
    }

    if (inf_int(5) / inf_int(10) != inf_int(0)) {
      cout << "FAIL: 5/10 (expected 0)" << endl;
      ok = false;
    }

    if (ok) {
      passed++;
      cout << endl;
    } else {
      failed++;
      cout << endl;
    }
  }

  // 나머지
  cout << "=== Modulo ===" << endl;
  {
    bool ok = true;

    inf_int r1 = inf_int(456) % inf_int(123);
    cout << "456 % 123 = " << r1;
    if (r1 == inf_int(87)) {
      cout << " OK" << endl;
    } else {
      cout << " FAIL (expected 87)" << endl;
      ok = false;
    }

    if (inf_int(100) % inf_int(10) != inf_int(0)) {
      cout << "FAIL: 100 % 10 (expected 0)" << endl;
      ok = false;
    }

    inf_int n(100), d(3);
    inf_int q = n / d;
    inf_int r = n % d;
    inf_int check = q * d + r;
    cout << "(100/3)*3 + 100%3 = " << check;
    if (check == inf_int(100)) {
      cout << " OK" << endl;
    } else {
      cout << " FAIL (expected 100)" << endl;
      ok = false;
    }

    if (ok) {
      passed++;
      cout << endl;
    } else {
      failed++;
      cout << endl;
    }
  }

  // 복합 대입
  cout << "=== Compound Assignment ===" << endl;
  {
    bool ok = true;

    inf_int a(100);
    a += inf_int(50);
    if (a != inf_int(150)) {
      cout << "FAIL: +=" << endl;
      ok = false;
    }

    inf_int b(100);
    b -= inf_int(30);
    if (b != inf_int(70)) {
      cout << "FAIL: -=" << endl;
      ok = false;
    }

    inf_int c(10);
    c *= inf_int(7);
    if (c != inf_int(70)) {
      cout << "FAIL: *=" << endl;
      ok = false;
    }

    inf_int d(100);
    d /= inf_int(4);
    if (d != inf_int(25)) {
      cout << "FAIL: /=" << endl;
      ok = false;
    }

    if (ok) {
      cout << "OK\n" << endl;
      passed++;
    } else {
      failed++;
      cout << endl;
    }
  }

  // 증감
  cout << "=== Increment/Decrement ===" << endl;
  {
    bool ok = true;

    inf_int a(100);
    inf_int b = ++a;
    if (a != inf_int(101) || b != inf_int(101)) {
      cout << "FAIL: prefix ++" << endl;
      ok = false;
    }

    inf_int c(100);
    inf_int d = c++;
    if (c != inf_int(101) || d != inf_int(100)) {
      cout << "FAIL: postfix ++" << endl;
      ok = false;
    }

    inf_int e(100);
    inf_int f = --e;
    if (e != inf_int(99) || f != inf_int(99)) {
      cout << "FAIL: prefix --" << endl;
      ok = false;
    }

    inf_int g(100);
    inf_int h = g--;
    if (g != inf_int(99) || h != inf_int(100)) {
      cout << "FAIL: postfix --" << endl;
      ok = false;
    }

    inf_int zero(0);
    --zero;
    if (zero != inf_int(-1)) {
      cout << "FAIL: 0-- (expected -1)" << endl;
      ok = false;
    }

    inf_int neg_one(-1);
    ++neg_one;
    if (neg_one != inf_int(0)) {
      cout << "FAIL: -1++ (expected 0)" << endl;
      ok = false;
    }

    if (ok) {
      cout << "OK\n" << endl;
      passed++;
    } else {
      failed++;
      cout << endl;
    }
  }

  // 단항
  cout << "=== Unary Operators ===" << endl;
  {
    bool ok = true;

    inf_int pos(123);
    if (-pos != inf_int(-123)) {
      cout << "FAIL: unary -" << endl;
      ok = false;
    }

    inf_int neg(-456);
    if (-neg != inf_int(456)) {
      cout << "FAIL: double negation" << endl;
      ok = false;
    }

    inf_int zero(0);
    if (-zero != inf_int(0)) {
      cout << "FAIL: -0 (expected 0)" << endl;
      ok = false;
    }

    if (+pos != pos) {
      cout << "FAIL: unary +" << endl;
      ok = false;
    }

    if (ok) {
      cout << "OK\n" << endl;
      passed++;
    } else {
      failed++;
      cout << endl;
    }
  }

  // static 헬퍼
  cout << "=== Static Helpers ===" << endl;
  {
    bool ok = true;

    inf_int a(123), b(456);
    if (inf_int::abs_add(a, b) != inf_int(579)) {
      cout << "FAIL: abs_add" << endl;
      ok = false;
    }

    inf_int c(456), d(123);
    if (inf_int::abs_subtract(c, d) != inf_int(333)) {
      cout << "FAIL: abs_subtract" << endl;
      ok = false;
    }

    inf_int e(100), f(200), g(100);
    int cmp1 = inf_int::abs_compare(e, f);
    int cmp2 = inf_int::abs_compare(f, e);
    int cmp3 = inf_int::abs_compare(e, g);

    if (cmp1 >= 0 || cmp2 <= 0 || cmp3 != 0) {
      cout << "FAIL: abs_compare" << endl;
      ok = false;
    }

    if (ok) {
      cout << "OK\n" << endl;
      passed++;
    } else {
      failed++;
      cout << endl;
    }
  }

  // 복합 표현식
  cout << "=== Complex Expressions ===" << endl;
  {
    bool ok = true;

    if ((inf_int(10) + inf_int(20)) * inf_int(3) != inf_int(90)) {
      cout << "FAIL: (10+20)*3 (expected 90)" << endl;
      ok = false;
    }

    if (inf_int(100) - inf_int(30) + inf_int(5) != inf_int(75)) {
      cout << "FAIL: 100-30+5 (expected 75)" << endl;
      ok = false;
    }

    if (-inf_int(100) + inf_int(200) != inf_int(100)) {
      cout << "FAIL: -100+200 (expected 100)" << endl;
      ok = false;
    }

    if (ok) {
      cout << "OK\n" << endl;
      passed++;
    } else {
      failed++;
      cout << endl;
    }
  }

  // 큰 수
  cout << "=== Large Numbers ===" << endl;
  {
    inf_int big1("12345678901234567890123456789012345678901234567890");
    inf_int big2("98765432109876543210987654321098765432109876543210");

    cout << "visual check:" << endl;
    cout << "sum: " << (big1 + big2) << endl;
    cout << "diff: " << (big2 - big1) << endl;
    cout << "999...999^2: "
         << (inf_int("999999999999999999") * inf_int("999999999999999999"))
         << endl;

    passed++;
    cout << endl;
  }

  // edge cases
  cout << "=== Edge Cases ===" << endl;
  {
    bool ok = true;

    inf_int int_max(2147483647);
    cout << "INT_MAX+1 = " << (int_max + inf_int(1)) << endl;
    if (int_max + inf_int(1) != inf_int("2147483648")) {
      cout << "FAIL" << endl;
      ok = false;
    }

    if (inf_int(9) + inf_int(9) != inf_int(18)) {
      cout << "FAIL: 9+9" << endl;
      ok = false;
    }

    if (inf_int(1) - inf_int(2) + inf_int(3) - inf_int(4) != inf_int(-2)) {
      cout << "FAIL: 1-2+3-4 (expected -2)" << endl;
      ok = false;
    }

    if (ok) {
      cout << "OK\n" << endl;
      passed++;
    } else {
      failed++;
      cout << endl;
    }
  }
  // 스트림
  cout << "=== Stream ===" << endl;
  {
    bool ok = true;

    cout << "[cout test]" << endl;
    inf_int test(12345);
    cout << "output: " << test << endl;

    inf_int neg(-67890);
    cout << "negative: " << neg << endl;
    cout << "cout OK\n" << endl;

    cout << "[cin test]" << endl;
    inf_int input_test;

    // 첫 번째 입력 (3000)
    cout << "input 3000: ";
    cin >> input_test;

    if (input_test != inf_int(3000)) {
      cout << "FAIL: expected 3000, got " << input_test << endl;
      ok = false;
    } else {
      cout << "OK: " << input_test << endl;
    }

    // 두 번째 입력 (-9999)
    cout << "input -9999: ";
    cin >> input_test;

    if (input_test != inf_int(-9999)) {  // ✅ -9999와 비교
      cout << "FAIL: expected -9999, got " << input_test << endl;
      ok = false;
    } else {
      cout << "OK: " << input_test << endl;
    }

    if (ok) {
      cout << "\ncin OK\n" << endl;
      passed++;
    } else {
      cout << endl;
      failed++;
    }
  }

  // 결과
  cout << "========================================" << endl;
  cout << "Passed: " << passed << " / Failed: " << failed << endl;
  cout << "========================================" << endl;

  if (failed == 0) {
    cout << "\nall pass" << endl;
  } else {
    cout << "\ncheck failed tests above" << endl;
  }

  return 0;
}
