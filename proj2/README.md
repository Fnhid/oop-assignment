## How to build & run

### In terminal:

협업 충돌 방지를 위해, 각자 다른 파일에서 브랜치 파서 작업하고, 
빌드 & 제출 시 하나의 main.cpp으로 합쳐서 제출하는 것이 좋아 보입니다.

Linux: 
```shell
cat constructors.cpp comparisons.cpp addition.cpp multiplication.cpp > inf_int.cpp
```

Windows:
```shell
cmd /c "type constructors.cpp comparisons.cpp addition.cpp multiplication.cpp > inf_int.cpp"
```

위 명령어를 실행하여 inf_int.cpp를 완성 시킨 후 아래 명령어를 실행하세요.
```shell
mkdir build
cd build
cmake ..
make
./Prob2 [FileName]
```



### What to implement

- [ ] inf_int()
- [ ] inf_int(int)
- [ ] inf_int(const char*)
- [ ] inf_int(const inf_int&)
- [ ] ~inf_int()

- [ ] operator=
- [ ] operator==, operator!=
- [ ] operator>, operator<
- [ ] operator<<  // 출력 스트림

- [ ] operator+
- [ ] operator-
- [ ] 헬퍼 함수들 (abs_add, abs_subtract 등)

- [ ] operator*
- [ ] main.cpp 테스트 프로그램 작성
- [ ] 보고서 초안 작성

#### 추가 구현
- [ ] operator>=, operator<=

- [ ] operator+=, operator-=
- [ ] operator*=

- [ ] operator/, operator%

- [ ] operator>>

- [ ] operator++(), operator++(int)  // ++i, i++

- [ ] operator--(), operator--(int)  // --i, i--

- [ ] operator-(), operator+()       // 단항 연산
