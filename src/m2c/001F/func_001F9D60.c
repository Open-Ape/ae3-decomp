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

s8 func_00257058(void *);
void func_00256EE0(void *, s32, s32);
void *func_00256F00(void *);
s32 func_001F7A34(void *);
void func_00256F90(void *, s32, s32, s32);
s32 func_00257080(void *, s32, s32);
void *func_0038AA78(void *, s32);
extern char D_00699D38[];

void func_001F9D60(Self *self)
{
    s32 v;
    s32 *pv;
    v = func_00257058(&self->items[self->sel].s[0]) * 100;
    v += func_00257058(&self->items[self->sel].s[1]);
    if (v == 0) {
        char *pad = D_00699D38;
        if (func_0038AA78(pad, 0) == (void *)1) {
            func_00256EE0(&self->items[self->sel].s[1], 0, 1);
            v = 1;
        } else if (func_0038AA78(pad, 0) == (void *)2) {
            func_00256EE0(&self->items[self->sel].s[1], 0, 99);
            v = 99;
        }
    }
    pv = &self->v75C;
    *pv = v;
    self->v760 = func_00257058(&self->items[self->sel].s[2]);
    self->v764 = func_00257058(&self->items[self->sel].s[3]);
    self->v758 = ((Pair *)func_00256F00(&self->items[self->sel].s[4]))->val;
    {
        s32 i;
        s32 n = func_001F7A34(pv);
        if (n < self->v764) {
            self->v764 = n;
            func_00256EE0(&self->items[self->sel].s[3], 0, n - 1);
        }
        {
            s32 value = n;
            self->items[self->sel].s[3].count = value;
        }
        for (i = 0; i < 31; i++) {
            if (i < n)
                func_00256F90(&self->items[self->sel].s[3], 0, i, (s8)(i + 1));
            else
                func_00256F90(&self->items[self->sel].s[3], 0, i, (s8)func_00257080(&self->items[self->sel].s[3], 0, 31));
        }
    }
}
