# GildedRose 기본 규칙
- 여러종류의 아이템을 판매하고 각 아이템은 자체의 Quality와 SellIn값을 갖는다.
- 아이템은 매일 한번씩 Quality와 SellIn값이 업데이트 된다.
- 30일동안 매일 한번씩 모든 아이템의 Quality와 SellIn값을 출력한다. 

## 공통 아이템 특성
- 아이템의 종류는 '일반', '치즈', '입장권', '전설' 4종류 이다.
- 아이템은 종류에 따라 Quality 변화 공식이 다르다.
- '치즈' 아이템은 'Aged Brie' 문자열과 정확히 일치하는 아이템을 의미한다.
- '입장권' 아이템은 'Backstage passes to a TAFKAL80ETC concert' 문자열과 정확히 일치하는 아이템을 의미한다.
- '전설' 아이템은 'Sulfuras, Hand of Ragnaros' 문자열과 정확히 일치하는 아이템을 의미한다.
- 위 3개 문자열과 다른 문자열은 모두 '일반' 아이템이다.
- 매일 SellIn값이 1씩 감소한다. SellIn값은 음수 가능.

## 일반 아이템 특성
- Quality의 범위는 0~50이다. 범위를 벗어나는 경우에는 업데이트 하지 않는다.
- 매일 Quality가 감소하며 SellIn이 양수이면 Quality는 1씩 감소, SellIn이 음수이면 2씩 감소한다.

## 치즈 아이템 특성
- Quality의 범위는 0~50이다. 범위를 벗어나는 경우에는 업데이트 하지 않는다.
- 매일 Quality가 증가하며 SellIn이 양수이면 1, 음수이면 2씩 증가한다.

## 전설 아이템 특성
- Quality 값은 80으로 고정이고 업데이트가 되지 않는다.

## 입장권 아이템 특성
- Quality의 범위는 0~50이다. 범위를 벗어나는 경우에는 업데이트 하지 않는다.
- SellIn이 10 이하일때 매일 Quality 2 증가
- SellIn이 5 이하일때 매일 Quality 3 증가
- SellIn이 0일 때 Quality 0으로 변경 (콘서트 당일 시작 시 SellIn=0인 경우 업데이트 후 Quality=0)