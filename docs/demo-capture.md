# 테트리스 실행 GIF

README의 GIF는 저장소의 `tetris.c`를 그대로 컴파일한 실행파일에서 얻은 콘솔 출력과 키 입력으로 만들었습니다. 콘솔 문자와 커서 위치를 1280×720 프레임에 배치하고, 입력 키 설명을 덧붙였습니다.

## 확인한 흐름

1. Game Start 선택, `README_Demo` 이름 입력
2. J/L 이동, I 회전, K 하강, A 즉시 낙하
3. P로 게임 종료
4. Record Output에서 방금 게임 기록 조회

## 빌드 환경과 명령

Windows, Zig 0.15.2의 C 컴파일러를 사용했습니다.

```powershell
zig cc -std=c11 -O2 -Wall tetris.c -o tetris.exe
.\tetris.exe
```

기존 Makefile을 통한 GCC 빌드 방법은 README에 있습니다. 이 GIF를 만들면서 게임 소스는 변경하지 않았습니다.
