# C 콘솔 테트리스

터미널에서 즐기는 테트리스입니다. 블록 이동·회전·낙하, 충돌 검사, 줄 삭제, 점수·레벨 계산과 게임 기록 조회까지 C 언어 하나의 소스 파일(`tetris.c`)로 구현했습니다.

<img src="docs/images/tetris-console-demo.gif" width="720" alt="게임 시작, 이름 입력, 이동·회전·즉시 낙하, 줄 삭제와 점수 증가, 게임 종료, 기록 조회까지의 콘솔 화면">

[시연 영상 재생](https://cdn.jsdelivr.net/gh/unknownamed/Tetris-implemented-in-C@a81b7e107fd570ff1735db3b05ffd04d047a34e0/docs/demo/playback.mp4) · 이 저장소의 `tetris.c`를 WSL Ubuntu의 GCC로 컴파일해 실제 콘솔 출력과 키 입력으로 만든 화면입니다. ([만든 방법](docs/demo-capture.md))

`C11` · `GCC / Clang` · `Makefile` · `GitHub Actions` · `Linked List`

| 항목 | 내용 |
| --- | --- |
| 저장소 등록 | 2025년 6월 14일 |
| 지원 환경 | Windows 콘솔, Linux·macOS 터미널 |
| CI | GitHub Actions에서 macOS 빌드(`make`)와 메뉴 종료 확인 |

## 주요 기능

| 기능 | 구현 내용 |
| --- | --- |
| 블록 생성 | 7종 테트로미노, 7개를 섞어 한 번씩 내놓는 7-bag 방식 |
| 조작 | 좌우 이동, 회전, 한 칸 하강, 즉시 낙하 |
| 게임 진행 | 충돌 검사, 블록 고정, 가득 찬 줄 삭제 |
| 점수·레벨 | 한 번에 지운 줄 수에 따른 점수, 누적 5줄·10줄에서 레벨 1→2→3, 낙하 간격 1.0초·0.8초·0.6초 |
| 미리보기 | 다음 블록 표시 |
| 게임 기록 | 이름·점수·시각을 연결 리스트로 관리, 이름 검색과 페이지 조회 |
| 플랫폼 처리 | Windows 콘솔 입력과 Linux·macOS 터미널 입력(`termios`) 분기 |

### 점수 계산

점수는 이번에 동시에 지운 줄 수와 현재 레벨로 정해집니다. 줄 수마다 기본값이 달라서, 한 줄씩 두 번 지우는 것보다 두 줄을 한 번에 지우는 쪽이 훨씬 높습니다. 레벨 2와 3에서는 각각 2배, 3배를 곱합니다.

| 레벨 1에서 한 번에 지운 줄 | 더하는 점수 |
| ---: | ---: |
| 1 | 1 |
| 2 | 20 |
| 3 | 300 |
| 4 | 4,000 |

### 게임 루프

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

## 실행 방법

GCC가 필요합니다. Ubuntu 24.04(WSL)에서 GCC 15.2로 아래 명령을 실행해 빌드되고, 메뉴가 뜨는 것을 확인했습니다.

```bash
git clone https://github.com/unknownamed/Tetris-implemented-in-C.git
cd Tetris-implemented-in-C
gcc -std=c11 -O2 -Wall tetris.c -o tetris
./tetris
```

`make`와 `make run`도 사용할 수 있습니다. [makefile](makefile)은 Windows에서 MinGW/MSYS2 GCC를, macOS에서 Clang 또는 설치된 GCC를 고릅니다. 이 환경에서는 `make`가 없어 직접 실행하지 못했고, macOS 빌드는 GitHub Actions에서 통과합니다.

UTF-8 문자와 커서 이동을 지원하는 터미널에서 실행하세요. 메뉴에서 `1`을 고르고 이름을 입력하면 게임이 시작됩니다. 이름은 공백 없이 29자까지입니다.

### 조작

| 키 | 동작 |
| --- | --- |
| `J` / `L` | 왼쪽 / 오른쪽 이동 |
| `K` | 한 칸 아래로 이동 |
| `I` | 블록 회전 |
| `A` | 바닥까지 즉시 낙하 |
| `P` | 현재 게임 종료 |

대문자와 소문자 모두 사용할 수 있습니다.

### 메뉴

1. **Game Start**: 새 게임
2. **Search history**: 이름으로 게임 기록 검색
3. **Record Output**: 게임 기록 페이지 조회
4. **QUIT**: 프로그램 종료

기록은 실행 중 메모리에서만 관리하며, 프로그램을 종료하면 사라집니다.

## 구조

```text
.
├── tetris.c           # 게임 전체 (입력, 충돌, 점수, 기록)
├── makefile           # Windows·Linux·macOS 빌드
├── .github/workflows/ci.yml
└── docs/
    ├── images/        # 실행 GIF
    ├── demo/          # 시연 영상
    └── demo-capture.md
```

주요 함수는 다음과 같습니다.

- `Control_Block`: 키 입력별 이동과 회전
- `Can_Move`, `Can_Rotate`: 벽·기존 블록과의 충돌 검사
- `Fix_Block`, `Delete_Block_Line`: 블록 고정과 줄 삭제
- `Caculate_point`, `Check_level_time_Drop`: 점수와 낙하 속도
- `Insert_UserData_to_List`, `search_result`: 연결 리스트 기반 기록 관리

## 참고

- [빌드·캡처 환경](docs/demo-capture.md)
