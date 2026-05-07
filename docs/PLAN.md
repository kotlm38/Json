# GildedRose 리팩토링 계획

## 1. 현황 분석

### 커버리지 (현재 90%)

| 파일 | 커버드 | 미커버 | 커버리지 |
|---|---|---|---|
| `gilded_rose.cpp` | 34 | 0 | 100% |
| `main.cpp` | 25 | 0 | 100% |
| `gilded_rose_test.cpp` | 1 | 6 | 14% |
| **전체** | **60** | **6** | **90%** |

### 근본 원인

`main.cpp`가 `#ifdef DBG` 분기로 두 가지 모드를 가진다.

```cpp
#ifdef DBG
int main() {
    ::testing::InitGoogleMock();
    return RUN_ALL_TESTS();   // 테스트 실행 모드
}
#else
int main() { /* 30일 시뮬레이션 모드 */ }
#endif
```

현재는 `DBG`가 정의되지 않아 시뮬레이션 모드로 빌드됨.
- `gilded_rose.cpp` 100% 커버: main.cpp 시뮬레이션이 모든 아이템 타입을 30일 순회하며 커버
- `gilded_rose_test.cpp` 14% 커버: `TEST()` 함수가 등록만 되고 `RUN_ALL_TESTS()`가 호출되지 않아 테스트 본문이 실행되지 않음

---

## 2. PRD vs 현재 구현 차이점

### 버그: Backstage passes 품질 초기화 시점

| | 설명 |
|---|---|
| **PRD** | `SellIn이 0이되면 Quality 0` → 업데이트 후 sellIn = 0이 되는 시점에 quality = 0 |
| **현재 코드** | `if (sellIn < 0)` → 업데이트 후 sellIn = -1이 될 때(즉, 하루 뒤) quality = 0 |

```
예시: sellIn=1 인 Backstage pass
  현재: sellIn 1→0, quality는 그대로 (콘서트 당일에도 품질 유지)
  PRD:  sellIn 1→0, quality = 0이어야 함
```

### 확인 필요: Sulfuras quality 고정값

- PRD: quality 값은 80으로 고정
- 현재 코드: quality를 변경하지 않을 뿐, 초기값 80을 강제하지 않음 (items 생성 시 80으로 세팅해야 함)

---

## 3. 리팩토링 전략

### 목표
1. `DBG` 매크로 없이 테스트가 항상 실행되도록 빌드 구조 개선
2. 포괄적인 테스트 케이스 추가 → gilded_rose_test.cpp 100% 커버
3. gilded_rose.cpp 가독성 개선
4. PRD 버그 수정

### 리팩토링 방향 (gilded_rose.cpp)

현재 코드의 문제:
- 깊은 중첩 if-else (최대 5단계)
- 아이템 이름 문자열이 로직 전체에 분산
- 단일 함수에 모든 타입 로직이 혼재

개선 방향: **메서드 추출 (Extract Method)** — 클래스 계층 없이 가독성만 확보하는 최소 리팩토링

```cpp
// 현재: 하나의 거대한 updateQuality()
void GildedRose::updateQuality() {
    for (...) {
        if (...) { if (...) { if (...) { ... } } }
        ...
    }
}

// 목표: 아이템 타입별 메서드 분리
void GildedRose::updateQuality() {
    for (auto& item : items) {
        updateItem(item);
    }
}

void GildedRose::updateItem(Item& item) {
    if (isSulfuras(item))       return;
    if (isAgedBrie(item))       updateAgedBrie(item);
    else if (isBackstagePass(item)) updateBackstagePass(item);
    else                        updateNormalItem(item);

    decrementSellIn(item);
    if (item.sellIn < 0)        applyExpiredEffect(item);
}
```

---

## 4. 단계별 실행 계획

### Phase 1: 빌드 구조 수정 (`main.cpp`)

`DBG` 매크로를 제거하고 main.cpp를 테스트 러너로 고정.
30일 시뮬레이션 출력이 필요하면 별도 함수로 분리하되, `main()`은 `RUN_ALL_TESTS()`를 호출.

```cpp
// main.cpp 변경 후
#include "gmock/gmock.h"

int main(int argc, char* argv[]) {
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
```

### Phase 2: 테스트 케이스 추가 (`gilded_rose_test.cpp`)

아래 시나리오를 모두 커버하는 테스트 작성.

#### 일반 아이템

| 테스트명 | 초기값 | 기대 결과 | 커버 목적 |
|---|---|---|---|
| `NormalItem_QualityDecreases` | sellIn=10, quality=20 | quality=19, sellIn=9 | 기본 감소 |
| `NormalItem_QualityDecreaseTwiceAfterSellIn` | sellIn=0, quality=10 | quality=8, sellIn=-1 | 기한 초과 2배 감소 |
| `NormalItem_QualityNeverBelowZero` | sellIn=0, quality=1 | quality=0 | 하한 경계 |
| `NormalItem_QualityAlreadyZero` | sellIn=5, quality=0 | quality=0 | quality=0 유지 |

#### Aged Brie

| 테스트명 | 초기값 | 기대 결과 | 커버 목적 |
|---|---|---|---|
| `AgedBrie_QualityIncreasesBeforeSellIn` | sellIn=5, quality=10 | quality=11 | 기본 증가 |
| `AgedBrie_QualityIncreasesTwiceAfterSellIn` | sellIn=0, quality=10 | quality=12 | 기한 초과 2배 증가 |
| `AgedBrie_QualityNeverExceedsFifty` | sellIn=5, quality=50 | quality=50 | 상한 경계 |
| `AgedBrie_QualityAtFortyNineAfterSellIn` | sellIn=0, quality=49 | quality=50 | 기한 초과 상한 경계 |

#### Sulfuras

| 테스트명 | 초기값 | 기대 결과 | 커버 목적 |
|---|---|---|---|
| `Sulfuras_NeverChanges` | sellIn=0, quality=80 | quality=80, sellIn=0 | 불변성 |
| `Sulfuras_NegativeSellIn_NeverChanges` | sellIn=-1, quality=80 | quality=80, sellIn=-1 | 음수 sellIn 불변 |

#### Backstage passes

| 테스트명 | 초기값 | 기대 결과 | 커버 목적 |
|---|---|---|---|
| `Backstage_QualityPlusOne_WhenSellInAboveTen` | sellIn=15, quality=20 | quality=21 | 기본 증가 |
| `Backstage_QualityPlusTwo_WhenSellInAtTen` | sellIn=10, quality=20 | quality=22 | sellIn=10 경계 |
| `Backstage_QualityPlusTwo_WhenSellInBelowTen` | sellIn=8, quality=20 | quality=22 | sellIn<11 |
| `Backstage_QualityPlusThree_WhenSellInAtFive` | sellIn=5, quality=20 | quality=23 | sellIn=5 경계 |
| `Backstage_QualityPlusThree_WhenSellInBelowFive` | sellIn=3, quality=20 | quality=23 | sellIn<6 |
| `Backstage_QualityZero_AfterConcert` | sellIn=0, quality=20 | quality=0 | 콘서트 후 |
| `Backstage_QualityNeverExceedsFifty` | sellIn=10, quality=49 | quality=50 | 상한 경계 |

### Phase 3: gilded_rose.cpp 리팩토링

1. 상수 정의: 아이템 이름 문자열을 `namespace` 내 `constexpr` 상수로 추출
2. 메서드 분리: `updateItem`, `updateNormalItem`, `updateAgedBrie`, `updateBackstagePass` 추출
3. 버그 수정: Backstage pass 품질 초기화 조건을 `sellIn < 0` → `sellIn <= 0`으로 수정 (PRD 기준)
4. `gilded_rose.h` 수정: 새 private 메서드 선언 추가

### Phase 4: 커버리지 100% 검증

```powershell
OpenCppCoverage.exe --sources C:\reviewer\GildedRose\GildedRose\*.cpp `
  --export_type=html:coverage `
  -- .\x64\Debug\GildedRose.exe
```

`coverage/index.html` 에서 전체 100% 확인.

---

## 5. 작업 우선순위 요약

```
1. main.cpp  → 테스트 러너로 전환 (DBG 제거)
2. gilded_rose_test.cpp → 18개 테스트 케이스 추가
3. gilded_rose.cpp → 메서드 추출 + 버그 수정
4. gilded_rose.h → private 메서드 선언 추가
5. 커버리지 재측정 → 100% 확인
```
