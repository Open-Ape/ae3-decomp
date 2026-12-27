#include "common.h"

typedef struct Block { u128 q[5]; } Block;
typedef struct Other Other;
struct Other { s32 (**vt)(Other *); };
typedef struct Kind { u8 pad0[0x48]; s32 kind; } Kind;
typedef struct Obj {
    u8 pad0[0x18];
    Other *other;
    u8 pad1C[4];
    _Bool busy;
    u8 pad21[0xF];
    Block data;
} Obj;

/* Remembers a hit by a stage object such as a car, which makes the monkey dizzy; during that reaction further hits
 * have no effect, other hits go to the inner process. */
s32 monkey_CityProcess_onHit(Obj *p, Kind *k, Block *src)
{
    if (p->busy) {
        return 3;
    }
    if (k && k->kind == 5) {
        p->data = *src;
        p->busy = 1;
        return 1;
    }
    if (p->other) {
        return p->other->vt[2](p->other);
    }
    return 0;
}
