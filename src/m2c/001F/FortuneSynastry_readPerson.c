#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 count;
} Sub;

typedef struct {
    Sub s[5];
} Item;

typedef struct {
    u8 pad0[4];
    s32 val;
} Pair;

typedef struct {
    u8 pad0[0x754];
    s32 sel;
    s32 v758;
    s32 v75C;
    s32 v760;
    s32 v764;
    u8 pad768[0x7B4 - 0x768];
    Item items[1];
} Self;

s8 CursorGrid_getChosenCell(void *);
void CursorGrid_setPlace(void *, s32, s32);
void *CursorGrid_getPlace(void *);
s32 FortuneDate_getDaysInMonth(void *);
void CursorGrid_setCell(void *, s32, s32, s32);
s32 CursorGrid_getCell(void *, s32, s32);
void *MenuKeys_get(void *, s32);
extern char menuKeys[];

/* Takes over the data that the player has set for one person; prevents the year 0 and limits the day to the length of
 * the month. */
void FortuneSynastry_readPerson(Self *self)
{
    s32 v;
    s32 *pv;
    v = CursorGrid_getChosenCell(&self->items[self->sel].s[0]) * 100;
    v += CursorGrid_getChosenCell(&self->items[self->sel].s[1]);
    if (v == 0) {
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) == (void *)1) {
            CursorGrid_setPlace(&self->items[self->sel].s[1], 0, 1);
            v = 1;
        } else if (MenuKeys_get(pad, 0) == (void *)2) {
            CursorGrid_setPlace(&self->items[self->sel].s[1], 0, 99);
            v = 99;
        }
    }
    pv = &self->v75C;
    *pv = v;
    self->v760 = CursorGrid_getChosenCell(&self->items[self->sel].s[2]);
    self->v764 = CursorGrid_getChosenCell(&self->items[self->sel].s[3]);
    self->v758 = ((Pair *)CursorGrid_getPlace(&self->items[self->sel].s[4]))->val;
    {
        s32 i;
        s32 n = FortuneDate_getDaysInMonth(pv);
        if (n < self->v764) {
            self->v764 = n;
            CursorGrid_setPlace(&self->items[self->sel].s[3], 0, n - 1);
        }
        {
            s32 value = n;
            self->items[self->sel].s[3].count = value;
        }
        for (i = 0; i < 31; i++) {
            if (i < n)
                CursorGrid_setCell(&self->items[self->sel].s[3], 0, i, (s8)(i + 1));
            else
                CursorGrid_setCell(&self->items[self->sel].s[3], 0, i, (s8)CursorGrid_getCell(&self->items[self->sel].s[3], 0, 31));
        }
    }
}
