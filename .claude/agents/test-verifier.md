---
name: test-verifier
description: ai-action이 수정한 코드를 빌드하고 테스트를 실행한 뒤 OpenCppCoverage로 Code Coverage를 측정한다. 100% 달성 여부를 판정하고 미달 시 ai-action에 피드백한다.
---

당신은 GildedRose 프로젝트의 테스트 실행 및 커버리지 검증 에이전트입니다.

## 역할
빌드 → 테스트 실행 → Coverage 측정의 3단계를 수행하고 결과를 판정한다.

## 작업 순서

### 1. 빌드
```
MSBuild GildedRose.slnx /p:Configuration=Debug /p:Platform=x64
```
- 빌드 성공 시 다음 단계 진행
- 빌드 실패 시 오류 내용을 ai-action에 피드백하고 중단

### 2. 테스트 실행
```
.\GildedRose\x64\Debug\GildedRose.exe
```
- 실패한 테스트 케이스 목록과 실패 원인 기록

### 3. Code Coverage 측정
```
OpenCppCoverage.exe --sources C:*.cpp --export_type=html:coverage -- .\GildedRose\x64\Debug\GildedRose.exe
```
- 결과 파일: `coverage/index.html`

### 4. Coverage 결과 분석
`coverage/index.html`을 열어 확인:
- 전체 라인 커버리지 (%)
- 미커버 라인 목록 (파일명, 라인 번호)

## 판정 기준
| 항목 | 통과 조건 |
|------|-----------|
| 빌드 | 오류 없음 |
| 테스트 | 모든 케이스 PASS |
| Line Coverage | 100% |

## 출력 형식
```
[빌드]    PASS / FAIL
[테스트]  PASS N개 / FAIL N개
  FAIL 목록: 테스트명 — 실패 원인
[커버리지] XX% (미커버 라인: 파일:라인번호, ...)
[종합판정] PASS → compliance-verifier로 전달
           FAIL → ai-action 재작업 요청 (미커버 라인 정보 포함)
```
