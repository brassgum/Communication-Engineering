# 통신공학 (Communication Engineering)

통신공학 과목의 실습 및 과제를 위한 프로젝트입니다.

## 프로젝트 구조

```text
.
├── Communication-Engineering.slnx
├── Homework-01
│   ├── Homework-01.vcxproj
│   ├── Homework-01.vcxproj.filters
│   ├── main.c
│   ├── sample.wav
│   ├── out/
│   └── x64/
│       ├── brassgum-Debug/
│       └── Debug/
├── Homework-02
│   ├── Homework-02.vcxproj
│   ├── Homework-02.vcxproj.filters
│   ├── main.c
│   └── x64/
│       ├── brassgum-Debug/
│       └── Debug/
├── LICENSE.txt
├── Makefile
└── x64/
    ├── brassgum-Debug/
    └── Debug/
```

## 개발 환경

### Linux

- GCC
- GNU Make

### Windows

- Visual Studio 2022 이상
- Desktop Development with C++ 워크로드

## 빌드 및 실행

### Linux

프로젝트를 빌드하고 실행하려면 다음 명령어를 사용합니다.

```bash
make run
```

빌드만 수행하려면:

```bash
make
```

빌드 결과물을 삭제하려면:

```bash
make clean
```

Linux 환경에서는 실행 파일 및 오브젝트 파일이 `out/` 디렉터리에 생성됩니다.

### Visual Studio

1. `Communication-Engineering.slnx` 열기
2. 실행할 과제 프로젝트(`Homework-01` 또는 `Homework-02`)를 시작 프로젝트로 설정
3. 원하는 빌드 구성(Debug/Release) 선택
4. **디버깅하지 않고 시작(Ctrl + F5)** 실행

Visual Studio에서는 빌드 결과물이 각 프로젝트의 `x64/` 디렉터리에 생성됩니다.

예시:

```text
Homework-01/x64/Debug/
Homework-01/x64/brassgum-Debug/

Homework-02/x64/Debug/
Homework-02/x64/brassgum-Debug/
```

## 과제 구성

### Homework-01

WAV 파일을 입력받아 신호를 분석하는 과제입니다.

입력 파일:

```text
Homework-01/sample.wav
```

Linux에서는 `make run` 명령 실행 시 해당 파일이 자동으로 프로그램에 전달됩니다.

### Homework-02

두 번째 실습 및 과제를 위한 프로젝트입니다.

Windows 환경에서는 `Homework-02` 프로젝트를 시작 프로젝트로 설정한 뒤 실행할 수 있습니다.

## 참고 사항

- Visual Studio에서 생성되는 `x64/`, `Debug/`, `*.tlog` 등은 빌드 산출물입니다.
- 빌드 환경에 따라 디렉터리 구조가 일부 달라질 수 있습니다.
- Git 저장소에는 소스 코드와 프로젝트 설정 파일만 관리하는 것을 권장합니다.
