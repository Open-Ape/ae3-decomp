/* Part of shop.cpp: it needs the headers of the C++ library and one more option of the compiler. */
#include <bits/c++config.h>
#define __USE_MALLOC 1
#include <vector>
#include "common.h"

/* The types of shop.h, but with the real vector. */
struct Name { s128 lo, hi; };
struct ShopStockItem {
    char name[0x1C];
    s32 saleCondition;              /* 0x1C */
    s32 noticeCondition;            /* 0x20 */
    s32 rank;                       /* 0x24 */
    s32 number;                     /* 0x28 */
};
struct ShopSeries {
    s32 code;
    std::vector<ShopStockItem> items;
};
struct ShopItem {
    Name name;
    s32 number;
    s32 series;
};

/* The state of the player (PlayerStatus in player_status.h). */
struct PlayerItems {
    u8 pad[0x306];
    bool owned[1];                  /* 0x306: for each thing of the stock */

    /* matching device: integer addition keeps the index as the first operand. */
    bool &has(s32 number) { return ((PlayerItems *)(number + (s32)this))->owned[0]; }
};

extern "C" {
s32 shop_isConditionMet(s32 condition);
s32 Random_int(void *, s32 low, s32 high);
Name Octaword_fromText(const char *);
extern PlayerItems playerStatus;
extern u8 gameRandom[];             /* the random numbers */
}

namespace std {
template<> void __simple_alloc<int, __malloc_alloc_template<0> >::deallocate(int *, size_t)
    __asm__("std_vector_s32_deallocate");
template<> void vector<int>::_M_insert_aux(iterator, const int &) __asm__("std_vector_s32_insert");
template<> void vector<int>::_M_fill_insert(iterator, size_type, const int &) __asm__("intVector_insertCopies");
}

/* What there is of a rank, among the things that can be bought at this point of the game. */
enum { RANK_HAS_OWNED = 1, RANK_HAS_NEW = 2, RANK_IS_OPEN = 4 };

/*
 * Takes a thing of the series that the player does not have yet, and gives it to them. The ranks are sold one after the
 * other: the thing comes from the lowest rank that has something new for sale, by chance. Returns false if there is none.
 */
extern "C" s32 ShopSeries_takeRandomItem(ShopSeries *self, ShopItem *item)
{
    std::vector<int> candidates;
    std::vector<int> ranks;
    PlayerItems *player = &playerStatus;

    candidates.reserve(self->items.size());
    for (size_t i = 0; i < self->items.size(); i++) {
        s32 rank = self->items[i].rank;
        if (ranks.size() <= rank)
            ranks.resize(rank + 1);
        if (shop_isConditionMet(self->items[i].saleCondition)) {
            ranks[rank] |= RANK_IS_OPEN;
            if (player->has(self->items[i].number))
                ranks[rank] |= RANK_HAS_OWNED;
            else
                ranks[rank] |= RANK_HAS_NEW;
        }
    }

    s32 lowest = -1;
    for (size_t i = 0; i < ranks.size(); i++) {
        if (ranks[i] == (RANK_IS_OPEN | RANK_HAS_NEW | RANK_HAS_OWNED) || ranks[i] == (RANK_IS_OPEN | RANK_HAS_NEW)) {
            if (lowest == -1)
                lowest = i;
        }
    }

    for (size_t i = 0; i < self->items.size(); i++) {
        if (!player->has(self->items[i].number) && shop_isConditionMet(self->items[i].saleCondition)
            && (lowest == -1 || lowest == self->items[i].rank))
            candidates.push_back(i);
    }

    if (candidates.empty())
        return 0;

    s32 pick = candidates[Random_int(gameRandom, 0, candidates.size())];
    player->has(self->items[pick].number) = true;
    item->name = Octaword_fromText(self->items[pick].name);
    item->number = self->items[pick].number;
    item->series = self->code;
    return 1;
}
