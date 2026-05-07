# Phase 3: gilded_rose.cpp 리팩토링 상세 계획

## 1. 현재 코드 문제점

### 1-1. 깊은 중첩 if-else (최대 5단계)

```
updateQuality()
  └─ for loop
       ├─ if (not Aged Brie && not Backstage)        ← 1단계
       │    └─ if (quality > 0)                       ← 2단계
       │         └─ if (not Sulfuras)                 ← 3단계
       │              └─ quality--
       └─ else
            └─ if (quality < 50)                      ← 2단계
                 ├─ quality++
                 └─ if (Backstage)                    ← 3단계
                      ├─ if (sellIn < 11)             ← 4단계
                      │    └─ if (quality < 50)       ← 5단계
                      └─ if (sellIn < 6)              ← 4단계
                           └─ if (quality < 50)       ← 5단계
```

### 1-2. 매직 스트링 분산

아이템 이름 문자열 `"Aged Brie"`, `"Backstage passes to a TAFKAL80ETC concert"`,
`"Sulfuras, Hand of Ragnaros"` 가 `gilded_rose.cpp` 내에 **총 7곳**에 분산.
오탈자 위험, 변경 시 누락 가능.

### 1-3. 단일 함수에 모든 타입 로직 혼재

`updateQuality()` 하나가 아이템 타입 구분 + 각 타입별 업데이트 + 기한 초과 처리를 모두 담당.

### 1-4. PRD 버그: Backstage passes 품질 초기화 시점

| | 조건 | 예시 (sellIn=1 → 업데이트 후) |
|---|---|---|
| **PRD** | "SellIn이 0이되면 Quality 0" → sellIn이 0이 되는 시점 | sellIn=0, quality=0 |
| **현재 코드** | `if (sellIn < 0)` → sellIn이 음수가 될 때 | sellIn=0, quality=23 (버그) |

`sellIn=1`인 Backstage pass: 현재는 콘서트 당일(sellIn=0)에도 quality가 유지되고,
그 다음 날(sellIn=-1)이 되어야 quality=0이 됨.
PRD 기준으로는 콘서트 당일에 quality=0이어야 함.

---

## 2. 리팩토링 전략: 메서드 추출 (Extract Method)

클래스 계층 없이, 기존 `GildedRose` 클래스 내에 private static 메서드를 추출하는 최소 리팩토링.
동작은 보존하고 가독성만 개선. 버그 수정은 별도 섹션에서 결정.

---

## 3. gilded_rose.h 변경

### Before
```cpp
class GildedRose
{
public:
    std::vector<Item>& items;
    GildedRose(std::vector<Item>& items);
    void updateQuality();
};
```

### After
```cpp
class GildedRose
{
public:
    std::vector<Item>& items;
    GildedRose(std::vector<Item>& items);
    void updateQuality();

private:
    static void updateItem(Item& item);
    static void updateNormalItem(Item& item);
    static void updateAgedBrie(Item& item);
    static void updateBackstagePass(Item& item);
    static void applyExpiredEffect(Item& item);
};
```

---

## 4. gilded_rose.cpp 변경

### Before (84줄, 단일 함수)
```cpp
void GildedRose::updateQuality()
{
    for (int i = 0; i < items.size(); i++)
    {
        if (items[i].name != "Aged Brie" && items[i].name != "Backstage passes to a TAFKAL80ETC concert")
        {
            if (items[i].quality > 0)
            {
                if (items[i].name != "Sulfuras, Hand of Ragnaros")
                {
                    items[i].quality = items[i].quality - 1;
                }
            }
        }
        else
        {
            if (items[i].quality < 50)
            {
                items[i].quality = items[i].quality + 1;

                if (items[i].name == "Backstage passes to a TAFKAL80ETC concert")
                {
                    if (items[i].sellIn < 11)
                    {
                        if (items[i].quality < 50)
                        {
                            items[i].quality = items[i].quality + 1;
                        }
                    }

                    if (items[i].sellIn < 6)
                    {
                        if (items[i].quality < 50)
                        {
                            items[i].quality = items[i].quality + 1;
                        }
                    }
                }
            }
        }

        if (items[i].name != "Sulfuras, Hand of Ragnaros")
        {
            items[i].sellIn = items[i].sellIn - 1;
        }

        if (items[i].sellIn < 0)
        {
            if (items[i].name != "Aged Brie")
            {
                if (items[i].name != "Backstage passes to a TAFKAL80ETC concert")
                {
                    if (items[i].quality > 0)
                    {
                        if (items[i].name != "Sulfuras, Hand of Ragnaros")
                        {
                            items[i].quality = items[i].quality - 1;
                        }
                    }
                }
                else
                {
                    items[i].quality = items[i].quality - items[i].quality;
                }
            }
            else
            {
                if (items[i].quality < 50)
                {
                    items[i].quality = items[i].quality + 1;
                }
            }
        }
    }
}
```

### After (메서드 추출 후)

```cpp
#include "gilded_rose.h"

using std::vector;
using std::string;

namespace {
    const string AGED_BRIE   = "Aged Brie";
    const string BACKSTAGE   = "Backstage passes to a TAFKAL80ETC concert";
    const string SULFURAS    = "Sulfuras, Hand of Ragnaros";
    const int    MAX_QUALITY = 50;
    const int    MIN_QUALITY = 0;
}

GildedRose::GildedRose(vector<Item>& items) : items(items) {}

void GildedRose::updateQuality() {
    for (auto& item : items) {
        updateItem(item);
    }
}

void GildedRose::updateItem(Item& item) {
    if (item.name == SULFURAS) return;

    if      (item.name == AGED_BRIE) updateAgedBrie(item);
    else if (item.name == BACKSTAGE) updateBackstagePass(item);
    else                             updateNormalItem(item);

    item.sellIn--;

    if (item.sellIn < 0) applyExpiredEffect(item);  // ← 버그 수정 시 <= 0
}

void GildedRose::updateNormalItem(Item& item) {
    if (item.quality > MIN_QUALITY)
        item.quality--;
}

void GildedRose::updateAgedBrie(Item& item) {
    if (item.quality < MAX_QUALITY)
        item.quality++;
}

void GildedRose::updateBackstagePass(Item& item) {
    if (item.quality >= MAX_QUALITY) return;

    item.quality++;
    if (item.sellIn < 11 && item.quality < MAX_QUALITY) item.quality++;
    if (item.sellIn <  6 && item.quality < MAX_QUALITY) item.quality++;
}

void GildedRose::applyExpiredEffect(Item& item) {
    if (item.name == AGED_BRIE) {
        if (item.quality < MAX_QUALITY) item.quality++;
    } else if (item.name == BACKSTAGE) {
        item.quality = MIN_QUALITY;
    } else {
        if (item.quality > MIN_QUALITY) item.quality--;
    }
}
```

---

## 5. PRD 버그 수정 여부 결정

### 수정 방법

`updateItem` 내 한 줄 변경:
```cpp
// 현재 (버그)
if (item.sellIn < 0) applyExpiredEffect(item);

// 수정 후 (PRD 준수)
if (item.sellIn <= 0) applyExpiredEffect(item);
```

### 수정 시 영향 범위

| sellIn (업데이트 전) | 업데이트 후 sellIn | 현재 동작 | 수정 후 동작 |
|---|---|---|---|
| 1 | 0 | quality 유지 (23) | quality = 0 |
| 0 | -1 | quality = 0 | quality = 0 (동일) |

`sellIn=1`인 Backstage pass만 행동이 바뀜. 기존 9개 테스트는 모두 `sellIn=0`으로 시작하므로 영향 없음.

### 수정 시 추가해야 할 테스트

```cpp
// gilded_rose_test.cpp에 추가
TEST(GildedRoseTest, BackstagePass_QualityZero_OnConcertDay) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 1, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(0,  app.items[0].quality);
    EXPECT_EQ(0,  app.items[0].sellIn);
}
```

> **결정 필요**: PRD 버그 수정 여부는 별도 확인 후 진행.
> 버그를 수정하면 테스트 1개 추가. 수정하지 않으면 테스트 추가 불필요.

---

## 6. 동작 등가성 검증표

리팩토링 전후 동작이 동일함을 보장하기 위한 추적표.

### updateNormalItem

| 조건 | 현재 | 리팩토링 후 |
|---|---|---|
| quality > 0 | quality-- | quality-- ✓ |
| quality = 0 | 변화 없음 | 변화 없음 ✓ |

### updateAgedBrie

| 조건 | 현재 | 리팩토링 후 |
|---|---|---|
| quality < 50 | quality++ | quality++ ✓ |
| quality = 50 | 변화 없음 | 변화 없음 ✓ |

### updateBackstagePass (sellIn 기준은 decrement 전)

| sellIn | 현재 | 리팩토링 후 |
|---|---|---|
| > 10 | quality +1 | quality +1 ✓ |
| 6~10 | quality +2 | quality +2 ✓ |
| 1~5 | quality +3 | quality +3 ✓ |
| quality = 50 진입 시 | 증가 없음 | 증가 없음 ✓ |

### applyExpiredEffect

| 타입 | 조건 | 현재 | 리팩토링 후 |
|---|---|---|---|
| Aged Brie | quality < 50 | quality++ | quality++ ✓ |
| Backstage | 무조건 | quality = 0 | quality = 0 ✓ |
| Normal | quality > 0 | quality-- | quality-- ✓ |
| Sulfuras | — | 진입 불가 (line 64) | 진입 불가 (early return) ✓ |

---

## 7. 실행 순서

```
1. gilded_rose.h   → private 메서드 5개 선언 추가
2. gilded_rose.cpp → 리팩토링 적용 (상수 정의 + 메서드 추출)
3. 빌드 + 테스트 9개 통과 확인
4. 커버리지 측정 → 100% 유지 확인
5. (선택) PRD 버그 수정: sellIn < 0 → sellIn <= 0
6. (선택) 버그 수정 테스트 추가 + 커버리지 재확인
```

---

## 8. 예상 결과

| 항목 | 리팩토링 전 | 리팩토링 후 |
|---|---|---|
| `updateQuality` 길이 | 74줄 (단일 함수) | 3줄 |
| 최대 중첩 단계 | 5단계 | 1단계 |
| 매직 스트링 등장 횟수 | 7회 | 0회 (상수로 대체) |
| 테스트 통과 | 9개 | 9개 (동일) |
| 커버리지 | 100% | 100% (유지) |
