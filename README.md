# C 콘솔 테트리스

블록 이동·회전·낙하, 충돌 검사, 줄 삭제, 점수·레벨 계산과 게임 기록 조회를 구현했습니다.

## 실제 실행 GIF

<img src="docs/images/tetris-console-demo.gif" width="720" alt="C 테트리스 게임 시작, 조작, 종료와 기록 조회">

[시연 영상 재생](https://cdn.jsdelivr.net/gh/unknownamed/Tetris-implemented-in-C@3f65a093456ca9ddb2f414b21ecda13491417ba6/docs/demo/playback.mp4)

게임 시작 → 이름 입력 → 이동·회전·즉시 낙하 → 게임 종료 → 기록 조회 흐름입니다. 원본 `tetris.c`를 Windows에서 컴파일하고, 실제 콘솔 출력과 키 입력을 16:9 GIF로 정리했습니다.

[빌드·캡처 환경](docs/demo-capture.md)

`C11` · `GCC / Clang` · `Console I/O` · `Linked List`

[게임 소스](tetris.c) · [빌드 설정](makefile)

## 한 줄을 두 번 지우는 것과 두 줄을 한 번에 지우는 것

이 게임에서는 블록을 움직이는 동안과 바닥에 놓인 뒤의 처리가 다릅니다. 고정된 블록이 채운 줄을 확인한 뒤, 이번에 동시에 지운 줄 수와 현재 레벨로 점수를 계산합니다. 그래서 같은 칸 수를 없애도 한 번에 몇 줄을 완성했는지에 따라 결과가 달라집니다.

| 레벨 1에서 한 번에 지운 줄 | 코드가 더하는 점수 |
| ---: | ---: |
| 1 | 1 |
| 2 | 20 |
| 3 | 300 |
| 4 | 4,000 |

레벨 1에서 한 줄씩 두 번 지우면 총 2점이고, 두 줄을 동시에 지우면 20점입니다. 레벨 2와 3에서는 각각 2배, 3배의 레벨 보너스를 적용합니다. 시연에서 블록을 낙하시킨 뒤 점수가 바뀌는 장면은 이 계산과 연결되고, 게임 종료 뒤에는 기록 조회 메뉴에서 결과를 읽을 수 있습니다. [줄 판정·점수·기록 구현](tetris.c)

## 주요 기능

| 기능 | 구현 내용 |
| --- | --- |
| 블록 생성 | 7종 테트로미노, 7-bag 방식의 블록 순서 |
| 조작 | 좌우 이동, 회전, 한 칸 하강, 즉시 낙하 |
| 게임 진행 | 충돌 검사, 블록 고정, 가득 찬 줄 삭제 |
| 점수·난이도 | 삭제한 줄에 따른 점수, 레벨 1~3의 낙하 간격 |
| 미리보기 | 다음 블록 표시 |
| 게임 기록 | 이름·점수·시각을 연결 리스트로 관리, 이름 검색과 페이지 조회 |
| 플랫폼 처리 | Windows 콘솔 입력 및 Linux/macOS 터미널 입력 분기 |

## 빌드 및 실행

GCC와 GNU Make가 필요합니다. Windows에서는 MinGW/MSYS2 GCC를 PATH에 등록하고, macOS에서는 Makefile이 Clang 또는 설치된 GCC를 선택합니다.

```bash
git clone https://github.com/unknownamed/Tetris-implemented-in-C.git
cd Tetris-implemented-in-C
make
make run
```

Windows에서 Make 없이 GCC로 빌드하는 예시:

```powershell
gcc -std=c11 -O2 -Wall tetris.c -o tetris.exe
.\tetris.exe
```

UTF-8 문자와 커서 이동을 지원하는 터미널에서 실행합니다. 실행 후 `1) Game Start`를 선택하고 이름을 입력합니다.

## 조작법

| 키 | 동작 |
| --- | --- |
| `J` | 왼쪽 이동 |
| `L` | 오른쪽 이동 |
| `K` | 한 칸 아래로 이동 |
| `I` | 블록 회전 |
| `A` | 바닥까지 즉시 낙하 |
| `P` | 현재 게임 종료 |

대문자와 소문자 모두 사용할 수 있습니다. 이름은 공백 없이 29자 이내로 입력합니다.

## 메뉴

1. **Game Start**: 새 게임
2. **Search history**: 이름으로 게임 기록 검색
3. **Record Output**: 게임 기록 페이지 조회
4. **QUIT**: 프로그램 종료

기록은 실행 중 메모리에서 관리합니다. 파일 저장·재실행 후 기록 복원 기능은 없습니다.

## 게임 루프

```mermaid
flowchart TD
    Start[블록 생성 / 다음 블록 표시] --> Input[키 입력 및 자동 낙하]
    Input --> Collision{더 내려갈 수 있는가?}
    Collision -->|예| Input
    Collision -->|아니오| Fix[블록 고정]
    Fix --> Lines[가득 찬 줄 삭제 / 점수·레벨 갱신]
    Lines --> Spawn{새 블록을 놓을 수 있는가?}
    Spawn -->|예| Start
    Spawn -->|아니오| End[게임 종료 / 기록 추가]
```

## 소스에서 볼 부분

- `Control_Block`: 키 입력별 이동과 회전
- `Can_Move`, `Can_Rotate`: 벽·기존 블록과 충돌 검사
- `Fix_Block`, `Delete_Block_Line`: 블록 고정과 줄 삭제
- `Caculate_point`, `Check_level_time_Drop`: 점수와 낙하 속도
- `Insert_UserData_to_List`, `search_result`: 연결 리스트 기반 기록 관리
