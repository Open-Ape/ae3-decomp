/* matching device: -fno-sched-interblock keeps the increment in the branch delay slot. */
#include "common.h"

/* The name, group and item layouts follow the quadword copies and iterator stride. */
typedef struct { s128 lo, hi; } Name;
typedef struct { u8 pad[0x2C]; s32 flag; } Item;
typedef struct { Item **begin, **end; u8 pad[0x18]; Name name; } Group;

extern Name D_007182A0;
s32 getAreaValues(void);
void Variables_setText(s32 *, s128 *, void *);

/* Makes the given point the one where the player returns and starts all points again at their first box; called when
 * the last box of a point is touched. */
void IfcReviveEx_setSpawnPoint(Group **self, const Name *key)
{
    Name copy, label;
    Item **it;
    s128 hi = key->hi;
    /* matching device: hold the lower half in t6 for both stores. */
    register s128 lo asm("t6") = key->lo;
    Group *group = *self;

    /* matching device: finish all three input loads before copying the name. */
    asm("" : "+r"(hi), "+r"(lo) : "r"(group));
    copy.hi = hi;
    /* matching device: write the upper half first. */
    asm("" : : "m"(copy.hi));
    copy.lo = lo;
    group->name.lo = copy.lo;
    /* matching device: reload the upper half from the stack. */
    asm("" : : "m"(copy) : "memory");
    group->name.hi = copy.hi;
    s32 *handle = (s32 *)getAreaValues();
    label = D_007182A0;
    Variables_setText(handle, &label.lo, &copy);

    it = 0;
    /* matching device: retain the empty iterator before loading the group. */
    asm("" : : "m"(it));
    Group *g = *self;
    /* matching device: reuse t7 for the end and the next cursor. */
    register Item **next asm("t7") = g->begin;
    it = next;
    /* matching device: materialize the initial iterator. */
    asm("" : : "m"(it));
    for (;;) {
        Item **cur = next;
        next = g->end;
        if (cur == next)
            break;
        next = cur + 1;
        it = next;
        Item *item = *cur;
        /* matching device: save the next iterator before clearing the flag. */
        asm("" : : "m"(it));
        item->flag = 0;
    }
}
