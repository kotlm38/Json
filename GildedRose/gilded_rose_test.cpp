#include "gmock/gmock.h"
#include "gilded_rose.h"

using std::vector;
using std::string;

TEST(GildedRoseTest, NormalItem_SellInPositive_QualityDecreasesBy1) {
    vector<Item> items;
    items.emplace_back("Foo", 5, 10);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(9, app.items[0].quality);
    EXPECT_EQ(4, app.items[0].sellIn);
}

TEST(GildedRoseTest, NormalItem_SellIn1_QualityDecreasesBy1_ThenSellInBecomesZero) {
    vector<Item> items;
    items.emplace_back("Foo", 1, 10);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(9, app.items[0].quality);
    EXPECT_EQ(0, app.items[0].sellIn);
}

TEST(GildedRoseTest, NormalItem_SellIn0_QualityDecreasesBy2) {
    vector<Item> items;
    items.emplace_back("Foo", 0, 10);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(8, app.items[0].quality);
    EXPECT_EQ(-1, app.items[0].sellIn);
}

TEST(GildedRoseTest, NormalItem_SellInNegative_QualityDecreasesBy2) {
    vector<Item> items;
    items.emplace_back("Foo", -1, 10);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(8, app.items[0].quality);
    EXPECT_EQ(-2, app.items[0].sellIn);
}

TEST(GildedRoseTest, NormalItem_QualityZero_NoChange) {
    vector<Item> items;
    items.emplace_back("Foo", 0, 0);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(0, app.items[0].quality);
}

TEST(GildedRoseTest, NormalItem_Quality50_DecreasesBy1) {
    vector<Item> items;
    items.emplace_back("Foo", 5, 50);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(49, app.items[0].quality);
}

TEST(GildedRoseTest, AgedBrie_SellInPositive_QualityIncreasesBy1) {
    vector<Item> items;
    items.emplace_back("Aged Brie", 5, 10);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(11, app.items[0].quality);
    EXPECT_EQ(4, app.items[0].sellIn);
}

TEST(GildedRoseTest, AgedBrie_SellInNegative_QualityIncreasesBy2) {
    vector<Item> items;
    items.emplace_back("Aged Brie", -1, 10);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(12, app.items[0].quality);
    EXPECT_EQ(-2, app.items[0].sellIn);
}

TEST(GildedRoseTest, AgedBrie_SellIn0_QualityIncreasesBy2) {
    vector<Item> items;
    items.emplace_back("Aged Brie", 0, 10);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(12, app.items[0].quality);
    EXPECT_EQ(-1, app.items[0].sellIn);
}

TEST(GildedRoseTest, AgedBrie_Quality49_IncreasesToMax50) {
    vector<Item> items;
    items.emplace_back("Aged Brie", 5, 49);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(50, app.items[0].quality);
}

TEST(GildedRoseTest, AgedBrie_Quality50_NoChange) {
    vector<Item> items;
    items.emplace_back("Aged Brie", 5, 50);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(50, app.items[0].quality);
}

TEST(GildedRoseTest, BackstagePass_SellIn11_QualityPlusOne) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 11, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(21, app.items[0].quality);
    EXPECT_EQ(10, app.items[0].sellIn);
}

TEST(GildedRoseTest, BackstagePass_SellIn10_QualityPlusTwo) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 10, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(22, app.items[0].quality);
    EXPECT_EQ(9, app.items[0].sellIn);
}

TEST(GildedRoseTest, BackstagePass_SellIn6_QualityPlusTwo) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 6, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(22, app.items[0].quality);
    EXPECT_EQ(5, app.items[0].sellIn);
}

TEST(GildedRoseTest, BackstagePass_SellIn5_QualityPlusThree) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 5, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(23, app.items[0].quality);
    EXPECT_EQ(4, app.items[0].sellIn);
}

TEST(GildedRoseTest, BackstagePass_SellIn1_UpdatedSellIn0_QualityPlusThree) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 1, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(23, app.items[0].quality);
    EXPECT_EQ(0, app.items[0].sellIn);
}

TEST(GildedRoseTest, BackstagePass_SellIn0_QualityBecomesZero) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 0, 20);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(0, app.items[0].quality);
    EXPECT_EQ(-1, app.items[0].sellIn);
}

TEST(GildedRoseTest, BackstagePass_Quality49_SellIn10_CappedAt50) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 10, 49);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(50, app.items[0].quality);
}

TEST(GildedRoseTest, BackstagePass_Quality50_SellIn10_NoChange) {
    vector<Item> items;
    items.emplace_back("Backstage passes to a TAFKAL80ETC concert", 10, 50);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(50, app.items[0].quality);
}

TEST(GildedRoseTest, Sulfuras_QualityFixed80) {
    vector<Item> items;
    items.emplace_back("Sulfuras, Hand of Ragnaros", 10, 80);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(80, app.items[0].quality);
}

TEST(GildedRoseTest, Sulfuras_SellInNoChange) {
    vector<Item> items;
    items.emplace_back("Sulfuras, Hand of Ragnaros", 10, 80);
    GildedRose app(items);
    app.updateQuality();
    EXPECT_EQ(10, app.items[0].sellIn);
}
