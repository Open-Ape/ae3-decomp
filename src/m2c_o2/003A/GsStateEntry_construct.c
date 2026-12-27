#include "common.h"

/* One parameter word of the descriptor: read as float, int or pointer. Reading the
 * descriptor through this union (alias set 0) is what gives retail's load/store order. */
typedef union Param {
    f32 f;
    s32 i;
    s32 *p;
} Param;

typedef struct Owner {
    u8 pad0[0x814];
    s32 x814; /* heap */
} Owner;

typedef struct Obj {
    s32 x0;
    s32 x4;    /* list head: next */
    s32 x8;    /* list head: prev */
    s32 xC;
    s32 x10;   /* s32 *: per-entry 6-quadword blocks */
    s32 x14;   /* s32 *: per-entry flags (zeroed) */
    Owner *x18;
    s32 x1C;
    f32 x20;   /* desc[0] */
    s32 *x24;  /* copy of desc[1].p[] */
    s32 x28;   /* desc[2]: entry count */
    s32 x2C;   /* desc[3..5] */
    s32 x30;
    s32 x34;
} Obj;

extern s32 I3dRender_createDrawQueue(s32, s32, s32, s32);
extern s32 I3dRender_allocateFromTop(s32, u32);

/* Fills a new entry for a drawing state: copies order, textures and options, and reserves six quadwords of GS settings
 * for each texture. */
s32 GsStateEntry_construct(Obj *obj, Owner *owner, Param *desc, s32 a3)
{
    s32 heap = owner->x814;
    s32 *buf;
    u32 i;

    obj->x0 = a3;
    obj->x4 = (s32)obj;
    obj->x8 = (s32)obj;
    obj->xC = I3dRender_createDrawQueue(heap, desc[3].i, desc[4].i, desc[5].i);
    obj->x18 = owner;
    obj->x10 = 0;
    obj->x1C = 0;
    obj->x24 = 0;
    {
        s32 n = desc[2].i;
        f32 f = desc[0].f;
        s32 a, b, c;
        obj->x28 = n;
        a = desc[3].i;
        b = desc[4].i;
        c = desc[5].i;
        obj->x20 = f;
        obj->x2C = a;
        obj->x30 = b;
        obj->x34 = c;
    }
    if (desc[2].i != 0) {
        buf = (s32 *)I3dRender_allocateFromTop(heap, ((u32)desc[2].i * 4 + 15) >> 4);
        obj->x10 = I3dRender_allocateFromTop(heap, ((u32)desc[2].i * 4 + 15) >> 4);
        obj->x14 = I3dRender_allocateFromTop(heap, ((u32)desc[2].i * 4 + 15) >> 4);
        obj->x24 = buf;
        for (i = 0; i < (u32)desc[2].i; i++) {
            buf[i] = desc[1].p[i];
            ((s32 *)obj->x10)[i] = I3dRender_allocateFromTop(heap, 6);
            ((s32 *)obj->x14)[i] = 0;
        }
    }
    return 0;
}
