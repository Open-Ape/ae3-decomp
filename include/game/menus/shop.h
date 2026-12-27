#ifndef GAME_MENUS_SHOP_H
#define GAME_MENUS_SHOP_H

/*
 * The stock of the four shops: which things exist, which of them the player has, and which can be bought at this point of the
 * game. The menus of the shops (original file shop_menu) ask it for the state of their goods and take things out of it.
 * C++ only.
 *
 * The stock comes from the file items.bin in /etc/shop. Each of its rows (ShopItemRow) is one thing: a film, a song, a text, a
 * picture. The things are sorted by two codes of up to four characters:
 *
 *   ShopCategory    what one of the goods on the counter stands for ("SND", "TEXT", "PLOT", "HINT", ...)
 *     ShopSeries    things that belong together
 *       ShopStockItem
 *
 * The player does not choose a thing but a category; the stock then takes one by chance. It never gives the same thing twice.
 * What the player has is kept in the state of the player (PlayerStatus::collected in player_status.h), not here.
 *
 * ShopPictures has nothing to do with the stock: it loads the pictures that the hobby shop sells, one by one.
 */

#include "game/types.h"

/* The state of a series or a category. The menus show it on the picture of the goods. */
enum ShopStockStatus {
    STOCK_UNKNOWN_CATEGORY = -1,    /* there is no such category */
    STOCK_VEILED = 0,               /* nothing to buy, and the player shall not know yet that there will be something */
    STOCK_NOT_YET = 1,              /* nothing to buy now, but later in the game */
    STOCK_FOR_SALE = 2,
    STOCK_SOLD_OUT = 3              /* the player has at least one thing, and nothing else is for sale or announced yet */
};

/*
 * A point of the game that a thing waits for, as a number in the file. Every number not listed here is never reached.
 *
 * If one of the upper eight bits is set, the player must have been in a room: bits 24 to 31 are the stage (as from
 * SHOP_STAGE_FIRST on), bits 0 to 3 the number of the room in it.
 */
enum ShopCondition {
    SHOP_ALWAYS = 0,                /* 1 is the same */
    SHOP_STAGE_FIRST = 2,           /* 2 to 28: the player has got beyond a stage of shop_conditionStages, or is in the second round */
    SHOP_STAGE_LAST = 28,
    SHOP_SPECTER2_CLEARED = 29,     /* no monkey is left to catch in the stage "specter2" */
    SHOP_SECOND_ROUND = 30,
    SHOP_300_MONKEYS = 32           /* 32 to 40: 300, 310, ... 380 monkeys are caught */
};

/* One thing, as it is in the file. A row without a name is the end. */
struct ShopItemRow {
    char name[0x10];                /* 0x00: key of its name and its text */
    char category[4];               /* 0x10 */
    char series[4];                 /* 0x14 */
    s32 saleCondition;              /* 0x18: ShopCondition: from then on it can be bought */
    s32 noticeCondition;            /* 0x1C: ShopCondition: from then on the player sees that it will come */
    s32 unknown_20[3];
    s32 rank;                       /* 0x2C: things of a lower rank are sold first */
};

/* sizeof is 0x30. */

/* The same in the memory. */
struct ShopStockItem {
    char name[0x10];                /* 0x00 */
    s32 unknown_10[3];              /* copied from the row, not used here */
    s32 saleCondition;              /* 0x1C */
    s32 noticeCondition;            /* 0x20 */
    s32 rank;                       /* 0x24 */
    s32 number;                     /* 0x28: place of the row in the file, and in PlayerStatus::collected */
};

/* sizeof is 0x2C. */

inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }

/* A std::vector of the library of the game, without its headers. The iterators are written as there: with plain pointers the
 * compiler would turn the loops over a vector around. */
template <class T>
struct ShopVector {
    struct Iterator {
        T *at;

        explicit Iterator(T *const &place) : at(place) {}
        T *const &base() const { return at; }
        Iterator operator+(const s32 &count) const { return Iterator(at + count); }
        s32 operator-(const Iterator &other) const { return base() - other.base(); }
        T &operator*() const { return *at; }
    };

    T *first, *last, *limit;

    Iterator begin() const { return Iterator(first); }
    Iterator end() const { return Iterator(last); }
    u32 size() const { return u32(end() - begin()); }
    T &operator[](u32 index) { return *(begin() + index); }
    void push_back(const T &item)
    {
        if (last != limit) {
            new ((void *)last) T(item);
            ++last;
        } else {
            insert(end(), item);
        }
    }
    void insert(Iterator place, const T &item);
};

struct ShopSeries {
    s32 code;                       /* four characters, the first one in the low byte */
    ShopVector<ShopStockItem> items; /* 0x04 */
};

struct ShopCategory {
    s32 code;
    ShopVector<ShopSeries> series;  /* 0x04 */
};

/* sizeof of both is 0x10. */

typedef ShopVector<ShopCategory> ShopCategories;

/* What a shop holds: only a pointer to the list. */
struct ShopStock {
    ShopCategories *categories;
};

/* A thing that was taken out of the stock. */
struct ShopItem {
    simd::Octaword name;            /* 0x00 */
    s32 number;                     /* 0x20: ShopStockItem::number */
    s32 series;                     /* 0x24: the code of its series */
};

/* ---- The pictures of the hobby shop ---------------------------------------------------------------------------------- */

/*
 * The archive /etc/shop/itemdata.bin with a set of textures for each number. A picture is asked for, arrives some frames later
 * and is then uploaded for the graphics chip.
 */
struct ShopPictureArchive {
    enum State { OPENS = 1, IS_OPEN = 2 };

    s32 file;                       /* 0x00: handle of the archive */
    s32 state;                      /* 0x04: OPENS until its table of contents is there */
    ShopVector<s32> requested;      /* 0x08: numbers of pictures that are on their way */
    ShopVector<s32> loaded;         /* 0x14: numbers of pictures that can be drawn */
};

/* sizeof is 0x20. */

struct ShopPictures {
    ShopPictureArchive *archive;
};

extern "C" {

s32 shop_codeFromText(const char *text);
s32 shop_isConditionMet(s32 condition);

/* The constructor makes an empty stock and counts the caught monkeys once; it is made anew for each visit of a shop. */
void ShopStock_construct_base(ShopStock *self);
void ShopStock_construct(ShopStock *self);
void ShopStock_destruct_base(ShopStock *self);
void ShopStock_destruct(ShopStock *self);
void ShopStock_load(ShopStock *self, const ShopItemRow *rows);
/* A ShopStockStatus. */
s32 ShopStock_getStatus(ShopStock *self, const char *category);
/* Takes a thing of the category by chance; from now on it belongs to the player. Returns false if nothing is for sale. */
bool ShopStock_takeRandomItem(ShopStock *self, const char *category, ShopItem *item);

void ShopPictures_construct_base(ShopPictures *self);
void ShopPictures_construct(ShopPictures *self);
void ShopPictures_destruct_base(ShopPictures *self);
void ShopPictures_destruct(ShopPictures *self);
/* Every frame. */
void ShopPictures_update(ShopPictures *self);
void ShopPictures_request(ShopPictures *self, s32 number);
void ShopPictures_free(ShopPictures *self, s32 number);
bool ShopPictures_isLoaded(ShopPictures *self, s32 number);
/* The textures of a picture as they are in the file, for ArchiveReader_construct. */
void *ShopPictures_getData(ShopPictures *self, s32 number);

}

#endif
