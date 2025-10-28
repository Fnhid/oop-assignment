// ===== addition =====
// operator+=

// operator++()
// operator++(int)
// operator--()
// operator--(int)

// static abs_add()
// static abs_subtract()
// static abs_compare()
/*
inf_int operator+(const inf_int& a, const inf_int& b) {

  unsigned int max_len = (a.length > b.length) ? a.length : b.length;
  char* temp = new char[max_len + 2]; // carry 자리 + null
  int carry = 0;
  unsigned int i;
  inf_int result;

    if(!a.thesign){
      char* temp2 = new char[a.length];
      for(i=0; i<a.length; i++){
        temp2[i] = (9 - (a.digit[i] -'0')) + '0';
      }
    }
    if(!b.thesign){
      char* temp2 = new char[b.length];
      for(i=0; i<b.length; i++){
        temp2[i] = (9 - (b.digit[i] -'0')) + '0';
      }
    }

    for (i = 0; i < max_len; i++) {
      int da = (i < a.length) ? a.digits[i] - '0' : 0;
      int db = (i < b.length) ? b.digits[i] - '0' : 0;
      int sum = da + db + carry;
      temp[i] = (sum % 10) + '0';
      carry = sum / 10;
    }


    if(carry != 0){
      //overflow 발생, 양수
      inf_int A(1);
      temp + A;
    }
    else{
      char* temp2 = new char[max_len];
      for(i=0; i<max_len; i++){
        temp2[i] = (9 - (temp[i] -'0')) + '0';
      }
    }

    inf_int result;
    delete[] result.digits;
    result.length = max_len;
    result.thesign = (carry != 0) ? true : false;
    result.digits = new char[max_len + 1];
    strcpy(result.digits, temp2);
    delete[] temp2;
    return result;

}
*/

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


inf_int& operator+=(const inf_int &n){
  *this = *this + n;
  return *this;
}

inf_int operator-(const inf_int& a, const inf_int&b){


}

inf_int& operator-=(const inf_int& rhs){
  *this = *this - rhs;
  return *this;
}


inf_int abs_add(const inf_int& a, const inf_int& b){
  inf_int A = a;
  inf_int B = b;
  A.thesign = true;
  B.thesifn = true;
  return A + B;
}
inf_int abs_subtract(const inf_int& a, const inf_int& b){
  inf_int A = a;
  inf_int B = b;
  A.thesign = true;
  B.thesifn = true;
  return A - B;
}
int abs_compare(const inf_int& a, const inf_int& b){
  if(a.length > b.length) return 1;
  if(a.length < b.length) return -1;
  for(int i = a.length -1; i>=0; i--){
    if(a.digit[i] > b.digit[i])
      return 1;
    if(a.digit[i] < b.digit[i])
      return -1;
  }
  return 0;
}