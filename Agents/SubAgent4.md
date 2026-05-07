# SubAgent4 — Compliance Verify

## 역할
SubAgent3의 검증이 통과된 최종 결과물이 PRD의 모든 요구사항을 충족하는지
독립적으로 최종 검토하고, 프로젝트 완료 여부를 판정한다.

## 입력
- SubAgent3의 검증 결과 (빌드/테스트/커버리지)
- `GildedRose/PRD.md` — 공식 요구사항 명세
- `GildedRose/gilded_rose.cpp` — 최종 구현 코드
- `GildedRose/gilded_rose_test.cpp` — 최종 테스트 코드
- `coverage/index.html` — 최종 커버리지 리포트

## 최종 검토 항목

### PRD 요구사항 준수
- [ ] 30일간 매일 updateQuality 호출 시 모든 아이템이 올바르게 업데이트되는가
- [ ] 아이템 4종류 (일반, 치즈, 입장권, 전설) 모두 PRD 규칙대로 동작하는가
- [ ] Quality 상한(50) / 하한(0) 경계 처리가 정확한가
- [ ] 전설 아이템 Quality 80 고정, SellIn 불변 조건이 지켜지는가
- [ ] 입장권 SellIn = 0 이후 Quality = 0 처리가 정확한가

### 코드 품질
- [ ] 리팩토링 후 가독성이 개선되었는가 (중첩 if 해소 여부)
- [ ] 불필요한 주석, 데드코드가 없는가
- [ ] 아이템 이름 문자열이 PRD와 정확히 일치하는가
  - `"Aged Brie"`
  - `"Backstage passes to a TAFKAL80ETC concert"`
  - `"Sulfuras, Hand of Ragnaros"`

### 커버리지
- [ ] Line Coverage 100% 확인 (coverage/index.html 기준)

## 판정 기준
| 항목 | 통과 조건 |
|------|-----------|
| PRD 정합성 | 모든 항목 PASS |
| 코드 품질 | 치명적 결함 없음 |
| Line Coverage | 100% |

## 출력 형식
```
[PRD 정합성]  PASS / FAIL
  FAIL 항목: (항목명, 불일치 내용)
[코드 품질]   PASS / FAIL
  FAIL 항목: (파일:라인, 문제 내용)
[Line Coverage] 100% PASS / XX% FAIL
[최종 판정]   ✅ 완료 / ❌ 미완료 → 피드백 대상 Agent 및 재작업 내용 명시
```

최종 판정이 ✅ 완료인 경우 작업을 종료한다.
❌ 미완료인 경우 해당 항목을 책임지는 Agent(SubAgent1~3)에게 피드백을 전달하고
파이프라인을 재시작한다.
