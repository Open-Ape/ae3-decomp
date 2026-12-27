#include "common.h"
#include "name_compare.h"

/* Two quadwords form the name tested at offsets 0xC0 and 0xD0. */
typedef struct { s128 lo, hi; } Name;
typedef struct { u8 pad[0xC0]; Name name; } Item;
typedef struct { s128 key; Item *item; } Lookup;

extern char D_007078D8[], D_007078F0[], D_007078F8[];
void MonkeyGround_construct(Lookup *, s128);
void surface_playSound(s128, Item *, char *, char *);
void effects_playAt(s128 *, Name *, s128);

/* Plays the sound of a monkey that jumps off the ground or lands on it, and starts the effect of that ground. */
void monkey_playJumpSound(s128 key, u8 flag)
{
    Lookup result;
    struct { s128 out; Name name; } params;
    Item *p;

    MonkeyGround_construct(&result, key);
    p = result.item;
    if (!p)
        return;
    if (flag)
        surface_playSound(key, p, D_007078D8, D_007078F0);
    else
        surface_playSound(key, p, D_007078D8, D_007078F8);

    s32 empty = emptyName(p->name.lo) && emptyName(p->name.hi);
    if (!(u8)empty) {
        params.name = p->name;
        effects_playAt(&params.out, &params.name, key);
    }
}
