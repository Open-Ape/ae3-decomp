#include "common.h"

typedef struct {
    s32 x0;
    void *x4;
    u8 x8, x9, xA, xB;
    s32 xC;
    s32 x10;
    s32 x14;
    f32 x18;
    s32 x1C;
    s32 x20;
    u8 *x24;
    f32 x28;
} S;

extern s32 StateStack_construct(void **p);
extern f32 soundThread_getSeconds(void);

/* Makes the state of a music task: no orders, no sequence, full volume, and the volume factor of the piece if there is
 * one. */
void BgmTaskState_construct(S *p, u8 *a1)
{
    p->x0 = 0;
    StateStack_construct(&p->x4);
    p->x24 = a1;
    p->xC = -1;
    p->x8 = 0;
    p->x9 = 0;
    p->xA = 0;
    p->xB = 0;
    p->x20 = 0;
    p->x14 = 0;
    p->x18 = soundThread_getSeconds();
    p->x10 = 0x7F;
    p->x1C = 0;
    if (p->x24 != 0) {
        p->x28 = *(f32 *)(p->x24 + 0xA0);
    } else {
        p->x28 = 1.0f;
    }
}
