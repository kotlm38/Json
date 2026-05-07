# SubAgent3 — Test Verify

## 역할
SubAgent2가 작성/수정한 코드와 테스트를 빌드·실행하고,
Code Coverage를 측정하여 100% 달성 여부를 확인한다.

## 입력
- SubAgent2의 변경 사항 요약
- `GildedRose/gilded_rose.cpp` — 수정된 구현 코드
- `GildedRose/gilded_rose_test.cpp` — 작성된 테스트 코드

## 작업 순서

### 1. 빌드
```
MSBuild GildedRose.slnx /p:Configuration=Debug /p:Platform=x64
```
- 빌드 오류 발생 시 오류 내용을 SubAgent2에 피드백하고 재작업 요청

### 2. 테스트 실행
```
.\GildedRose\x64\Debug\GildedRose.exe
```
- 실패한 테스트 케이스 목록과 실패 원인을 기록

### 3. Code Coverage 측정
```
OpenCppCoverage.exe --sources C:*.cpp --export_type=html:coverage -- .\x64\Debug\GildedRose.exe
```
- 결과 파일: `coverage/index.html`

### 4. Coverage 결과 분석
`coverage/index.html`을 열어 아래 항목을 확인한다.
- 전체 라인 커버리지 (%)
- 미커버 라인 목록 (파일명, 라인 번호)
- 브랜치 커버리지 (가능한 경우)

## 판정 기준
| 항목 | 통과 조건 |
|------|-----------|
| 빌드 | 오류 없음 |
| 테스트 | 모든 케이스 PASS |
| Line Coverage | 100% |

## 출력 형식
```
[빌드]   PASS / FAIL
[테스트] PASS N개 / FAIL N개
  FAIL 목록: (테스트명, 실패 원인)
[커버리지] XX% (미커버 라인: 파일:라인번호, ...)
[종합판정] PASS / FAIL → SubAgent4로 전달 / SubAgent2 재작업 요청
```

통과 시 결과를 SubAgent4에 전달한다.
실패 시 미커버 라인 정보를 SubAgent2에 피드백하여 테스트 보완을 요청한다.
