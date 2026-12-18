/* matching device: -fno-schedule-insns -fno-schedule-insns2 preserve the order of the field copies. */
#include "common.h"

/* The two aligned halves, byte flags and scalar fields follow the copy offsets. */
typedef struct {
    s128 low, high;
    u8 flags[6];
    f32 x28, x2C, x30;
    s32 i34;
    f32 x38;
    u8 b3C;
    f32 x40, x44, x48;
    s32 i4C;
    f32 x50;
    u8 b54;
    f32 x58, x5C, x60;
    s32 i64;
    f32 x68;
    u8 b6C;
    f32 x70, x74, x78;
    s32 i7C;
    f32 x80;
    u8 b84;
    s32 i88;
} Record;

void func_002A8618(Record *dst, const Record *src)
{
    f32 x28 = src->x28;
    s128 low = src->low;
    dst->x28 = x28;
    u8 flags0 = src->flags[0];
    f32 x30 = src->x30;
    u8 flags1 = src->flags[1];
    f32 x2C = src->x2C;
    /* matching device: hold flags2 in t4 until the destination store. */
    register u8 flags2 asm("t4") = src->flags[2];
    /* matching device: hold flags3 in t3 until the destination store. */
    register u8 flags3 asm("t3") = src->flags[3];
    /* matching device: hold flags4 in t2 until the destination store. */
    register u8 flags4 asm("t2") = src->flags[4];
    /* matching device: hold flags5 in t1 until the destination store. */
    register u8 flags5 asm("t1") = src->flags[5];
    dst->x30 = x30;
    dst->flags[0] = flags0;
    dst->x2C = x2C;
    f32 x38 = src->x38;
    dst->low = low;
    dst->flags[1] = flags1;
    dst->flags[2] = flags2;
    dst->flags[3] = flags3;
    dst->flags[4] = flags4;
    dst->flags[5] = flags5;

    s128 high = src->high;
    s32 i34 = src->i34;
    u8 b3C = src->b3C;
    /* matching device: hold x40 in $f1 until the destination store. */
    register f32 x40 asm("$f1") = src->x40;
    /* matching device: hold x44 in $f2 until the destination store. */
    register f32 x44 asm("$f2") = src->x44;
    dst->x38 = x38;
    dst->high = high;
    dst->i34 = i34;
    dst->b3C = b3C;
    dst->x40 = x40;
    dst->x44 = x44;

    f32 x48 = src->x48;
    dst->x48 = x48;

    s32 i4C = src->i4C;
    f32 x50 = src->x50;
    /* matching device: hold b54 in t6 until the destination store. */
    register u8 b54 asm("t6") = src->b54;
    dst->x50 = x50;
    dst->i4C = i4C;
    dst->b54 = b54;

    f32 x58 = src->x58;
    f32 x5C = src->x5C;
    f32 x60 = src->x60;
    s32 i64 = src->i64;
    /* matching device: hold x68 in $f3 until the destination store. */
    register f32 x68 asm("$f3") = src->x68;
    /* matching device: hold b6C in t6 until the destination store. */
    register u8 b6C asm("t6") = src->b6C;
    dst->i64 = i64;
    dst->b6C = b6C;
    dst->x58 = x58;
    dst->x5C = x5C;
    dst->x60 = x60;
    dst->x68 = x68;

    s32 i88 = src->i88;
    f32 x70 = src->x70;
    f32 x74 = src->x74;
    f32 x78 = src->x78;
    s32 i7C = src->i7C;
    f32 x80 = src->x80;
    u8 b84 = src->b84;
    dst->i88 = i88;
    dst->x70 = x70;
    dst->x74 = x74;
    dst->x78 = x78;
    dst->i7C = i7C;
    dst->x80 = x80;
    dst->b84 = b84;
}
