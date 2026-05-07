#include "gilded_rose.h"

using std::vector;
using std::string;

static const string AGED_BRIE = "Aged Brie";
static const string BACKSTAGE_PASS = "Backstage passes to a TAFKAL80ETC concert";
static const string SULFURAS = "Sulfuras, Hand of Ragnaros";

static void updateNormal(Item& item)
{
    if (item.quality > 0)
        item.quality -= 1;
    item.sellIn -= 1;
    if (item.sellIn < 0 && item.quality > 0)
        item.quality -= 1;
}

static void updateAgedBrie(Item& item)
{
    if (item.quality < 50)
        item.quality += 1;
    item.sellIn -= 1;
    if (item.sellIn < 0 && item.quality < 50)
        item.quality += 1;
}

static void updateBackstagePass(Item& item)
{
    if (item.sellIn == 0)
    {
        item.sellIn -= 1;
        item.quality = 0;
        return;
    }

    if (item.quality < 50)
    {
        item.quality += 1;
        if (item.sellIn < 11 && item.quality < 50)
            item.quality += 1;
        if (item.sellIn < 6 && item.quality < 50)
            item.quality += 1;
    }
    item.sellIn -= 1;
}

GildedRose::GildedRose(vector<Item>& items) : items(items)
{
}

void GildedRose::updateQuality()
{
    for (auto& item : items)
    {
        if (item.name == SULFURAS)
            continue;
        else if (item.name == AGED_BRIE)
            updateAgedBrie(item);
        else if (item.name == BACKSTAGE_PASS)
            updateBackstagePass(item);
        else
            updateNormal(item);
    }
}
