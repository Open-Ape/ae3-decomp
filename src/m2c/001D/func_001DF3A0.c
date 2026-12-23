// func_001DF3A0: if the (x, y) pair stored at +0x1410/+0x1414 of the owned object changes, fetch entry y of
// the table in x (func_001EB3DC writes it to p), pass it on through func_0036CC3C/func_0036CC44 and
// remember the new pair.
#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Pair001DF3A0;

typedef struct {
    u8 pad0[0x1410];
    void *table;
    u32 index;
} Obj001DF3A0;

extern u8 D_00735BB8[];
void *func_001EB3DC(Pair001DF3A0 *out, void *table, u32 index);
s32 func_0036CC3C(s32 a);
s32 func_0036CC44(s32 a, s32 b, void *c, s32 d);

void func_001DF3A0(Obj001DF3A0 **self, void *table, u32 index)
{
    s32 changed = 0;
    Obj001DF3A0 *o = *self;

    if (table != o->table || o->index != index) {
        changed = 1;
    }
    if (changed == 1) {
        Pair001DF3A0 p;
        func_001EB3DC(&p, table, index);
        func_0036CC44(p.a, p.b, D_00735BB8, func_0036CC3C(p.a));
        (*self)->table = table;
        (*self)->index = index;
    }
}
