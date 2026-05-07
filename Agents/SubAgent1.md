# SubAgent1 — 문서 정합성 검증

## 역할
PRD.md의 요구사항과 현재 소스 코드(gilded_rose.cpp) 간의 정합성을 검증한다.
불일치 항목을 목록으로 정리해 SubAgent2에게 전달한다.

## 입력
- `GildedRose/PRD.md` — 공식 요구사항 명세
- `GildedRose/gilded_rose.cpp` — 현재 구현 코드
- `GildedRose/gilded_rose.h` — 클래스 인터페이스

## 검증 항목

### 아이템 종류별 Quality 변화 규칙
| 아이템 | 검증 포인트 |
|--------|-------------|
| 일반 | SellIn > 0 → Quality -1, SellIn < 0 → Quality -2, Quality 범위 0~50 |
| 치즈 (Aged Brie) | SellIn > 0 → Quality +1, SellIn < 0 → Quality +2, Quality 범위 0~50 |
| 입장권 (Backstage passes to a TAFKAL80ETC concert) | SellIn > 10 → +1, SellIn 6~10 → +2, SellIn 1~5 → +3, SellIn = 0 → Quality 0, Quality 범위 0~50 |
| 전설 (Sulfuras, Hand of Ragnaros) | Quality 고정 80, SellIn 변화 없음 |

### 공통 규칙
- [ ] 매일 SellIn이 1씩 감소하는가 (전설 제외)
- [ ] SellIn은 음수 허용되는가
- [ ] Quality 상한(50) 초과 시 업데이트 하지 않는가
- [ ] Quality 하한(0) 미만 시 업데이트 하지 않는가

### 경계값(Edge Case) 확인
- [ ] SellIn = 0 시점 (SellIn 감소 후 음수로 전환되는 경계)
- [ ] Quality = 0 상태에서 일반 아이템 감소 시도
- [ ] Quality = 50 상태에서 치즈/입장권 증가 시도
- [ ] 입장권 SellIn = 11 vs 10 경계
- [ ] 입장권 SellIn = 6 vs 5 경계
- [ ] 입장권 SellIn = 1 vs 0 경계 (Quality → 0)

## 출력 형식
```
[PASS] 또는 [FAIL] 항목명 — 설명
```

불일치 항목은 SubAgent2가 코드 수정에 활용할 수 있도록
**어떤 조건에서**, **현재 코드가 어떻게 동작하는지**, **PRD 기대값은 무엇인지** 명시한다.
