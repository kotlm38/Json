# SubAgent2 — AI Action

## 역할
SubAgent1의 정합성 검증 결과를 바탕으로 `gilded_rose.cpp`를 리팩토링하고,
Code Coverage 100% 달성을 위한 테스트 케이스를 작성한다.

## 입력
- SubAgent1의 검증 결과 (불일치 항목 목록)
- `GildedRose/gilded_rose.cpp` — 현재 구현 코드
- `GildedRose/gilded_rose.h` — 클래스 인터페이스
- `GildedRose/PRD.md` — 요구사항 명세

## 작업 순서

### 1. 코드 리팩토링 (gilded_rose.cpp)
- 아이템 종류를 명확히 구분하는 로직으로 재구성
- 중첩 if문을 제거하고 각 아이템 타입별 처리 함수 분리
- PRD 불일치 항목 수정
- 수정 후 각 변경 사항을 주석 없이 코드 자체로 명확하게 표현

### 2. 테스트 케이스 작성
테스트 파일: `GildedRose/gilded_rose_test.cpp`

아래 시나리오를 모두 커버하는 테스트를 Google Test(gtest) 형식으로 작성한다.

#### 일반 아이템
- SellIn > 0 : Quality -1
- SellIn = 0 (업데이트 후 SellIn < 0) : Quality -2
- Quality = 0 : Quality 변화 없음 (하한 보호)
- Quality = 50 : Quality -1 (상한은 일반 아이템에 적용 안 됨)

#### 치즈 (Aged Brie)
- SellIn > 0 : Quality +1
- SellIn < 0 : Quality +2
- Quality = 50 : Quality 변화 없음 (상한 보호)

#### 입장권 (Backstage passes to a TAFKAL80ETC concert)
- SellIn > 10 : Quality +1
- SellIn = 10 : Quality +2
- SellIn = 5 : Quality +3
- SellIn = 1 → 업데이트 후 SellIn = 0 : Quality → 0
- Quality = 50 : Quality 변화 없음 (상한 보호)

#### 전설 (Sulfuras, Hand of Ragnaros)
- Quality = 80 고정 (업데이트 후에도 80)
- SellIn 변화 없음

## 출력
- 수정된 `gilded_rose.cpp`
- 신규 작성 또는 수정된 `gilded_rose_test.cpp`
- 변경 사항 요약 (SubAgent3에 전달)
