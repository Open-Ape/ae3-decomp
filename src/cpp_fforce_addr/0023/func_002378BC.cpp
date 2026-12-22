/* Sets up which items and skills the player owns for a named starting state, then stores that name. Names are inferred.
 * matching device: -fforce-addr keeps the item and skill loops indexed. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Packs the four word comparisons into one doubleword: all ones when the quadwords are equal. */
static inline u64 packedEqual(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    return full;
}

static inline s32 equalHalf(u128 a, u128 b)
{
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~packedEqual(a, b)));
    return result;
}

struct Name {
    u128 lo, hi;
};

/* Compares a key with a constant name through a local copy of that name. */
static inline bool equalCopy(const Name &key, Name &copy, const Name &name)
{
    bool equal = false;
    u128 low = name.lo;
    u128 high = name.hi;
    /* matching device: the first store waits for the second load. */
    asm("" : "=m"(copy.lo), "+r"(high));
    copy.lo = low;
    u64 differs = ~packedEqual(key.lo, low);
    s32 same;
    /* matching device: the test waits for the cleared result and the first store, and the second store waits for the
     * test and fills the branch delay slot. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(differs), "r"(equal), "m"(copy.lo), "m"(copy.hi));
    copy.hi = high;
    if (same)
        equal = equalHalf(key.hi, high);
    return equal;
}

/* A starting state: the last item and the last skill it unlocks. The list ends with an empty name. */
struct Start {
    const char *name;
    s32 lastItem, lastSkill;
};

/* Partial layout. Items and skills hold 1 when locked and 2 when owned; the four slots hold the selected items. */
struct Player {
    u8 pad[0x1C];
    s32 skills[8];
    s32 items[12];
    s32 slots[4];
};

extern "C" {
extern const Start D_006E95C0[];
extern const Name D_006E9720, D_006E9740;
extern Player D_00649910;
s32 strcmp(const char *, const char *);
s32 *func_002716BC();
void func_003714F4(s32 *, const Name &, const Name &);

void func_002378BC(const Name &key)
{
    const Start *start = D_006E95C0;
    while (start->name && strcmp(start->name, (const char *)&key))
        ++start;

    Player *player = &D_00649910;
    Name copy;
    s32 i;
    for (i = 0; i <= start->lastItem; ++i)
        player->items[i] = 2;
    for (; i < 12; ++i)
        player->items[i] = 1;
    for (i = 0; i <= start->lastSkill; ++i)
        player->skills[i] = 2;
    for (; i < 8; ++i)
        player->skills[i] = 1;

    player->slots[2] = 0;
    player->slots[3] = 1;
    player->slots[1] = 2;
    player->slots[0] = 0;
    if (player->items[4] == 2)
        player->slots[2] = 4;
    if (player->items[7] == 2)
        player->slots[0] = 7;
    if (equalCopy(key, copy, D_006E9720)) {
        player->items[2] = 2;
        player->slots[3] = 0;
    }
    s32 *table = func_002716BC();
    func_003714F4(table, copy = D_006E9740, key);
}
}
