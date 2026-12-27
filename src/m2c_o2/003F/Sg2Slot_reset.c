// Sg2 (-O2 -G0 module): resets entry idx (< 0x30, checked by Sg2Slot_isGoodIndex) of the 0xE8-byte table D_0074B700.
// Matching notes:
// - The table must be indexed directly (D_0074B700[idx].field), not through a pointer: GCC then splits each field
//   address into a 16-byte-aligned DECL_FIELD_OFFSET part (added to idx*0xE8 + D, giving the separate base registers
//   p+0x10/0x30/0x50/0x70/0x90/0xA0/0xB0/0xD0 retail has) and a small bit offset. The struct needs 8-byte alignment
//   (the s64 at 0x10) so that SI fields are not folded back into p+offset.
// - The nested 0x18-byte SgBuf at 0x80/0x98 and the SgX/SgY sub-structs put 0xA4 on the 0x90 base, 0xC4 on 0xB0 and
//   0xE0 on 0xD0; the s16 pair at 0x7C is an array so element [1] (0x7E) is addressed directly from p.
// - With real field accesses the stores do not alias each other, so the order is the scheduler's: the 33rd store
//   (yD4.c) flushes the pending-memory list; stores holding the last use of a register go first, the rest follow
//   source order. The statement order below is what reproduces retail.
#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    u8 *start;
    u8 *cur;
    u8 *end;
} SgBuf;

typedef struct {
    f32 a;
    s32 b;
    s32 c;
    f32 d;
    s32 e;
    s32 f;
} SgX;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    f32 d;
} SgY;

typedef struct {
    s32 f00, f04, f08, f0C;
    s64 f10;
    s32 f18, f1C;
    s32 f20, f24, f28, f2C;
    s32 f30, f34, f38, f3C;
    s32 f40, f44, f48, f4C;
    s32 f50, f54, f58, f5C;
    s32 f60, f64, f68, f6C;
    s32 f70, f74, f78;
    s16 f7C[2];
    SgBuf b80;
    SgBuf b98;
    s32 fB0, fB4;
    SgX xB8;
    f32 fD0;
    SgY yD4;
    f32 fE4;
} Ch;

extern u8 D_0069E1E0[];
extern Ch D_0074B700[];
s32 Sg2Slot_isGoodIndex(s32);

void Sg2Slot_reset(s32 idx) {
    f32 z;
    if (Sg2Slot_isGoodIndex(idx)) {
        z = 0.0f;
        D_0074B700[idx].f7C[1] = 1;
        D_0074B700[idx].f00 = 0;
        D_0074B700[idx].f08 = 0;
        D_0074B700[idx].f04 = 0;
        D_0074B700[idx].f20 = 0;
        D_0074B700[idx].f1C = -1;
        D_0074B700[idx].f3C = 0x7F;
        D_0074B700[idx].f38 = 0x7F;
        D_0074B700[idx].f44 = 0x7F;
        D_0074B700[idx].f58 = 0x40;
        D_0074B700[idx].f54 = 0x40;
        D_0074B700[idx].f50 = -1;
        D_0074B700[idx].f78 = 0x1000;
        D_0074B700[idx].f30 = 0;
        D_0074B700[idx].f60 = 0;
        D_0074B700[idx].b80.cur = D_0069E1E0;
        D_0074B700[idx].b80.start = D_0069E1E0;
        D_0074B700[idx].b80.end = D_0069E1E0 + 0x3C;
        D_0074B700[idx].b80.a = 0;
        D_0074B700[idx].b98.cur = D_0069E1E0;
        D_0074B700[idx].b98.b = 0;
        D_0074B700[idx].f70 = -1;
        D_0074B700[idx].f7C[0] = 1;
        D_0074B700[idx].f34 = 0x1000;
        D_0074B700[idx].b98.end = D_0069E1E0 + 0x3C;
        D_0074B700[idx].f18 = -1;
        D_0074B700[idx].f40 = 0x7F;
        D_0074B700[idx].f5C = -1;
        D_0074B700[idx].f64 = 0x40;
        D_0074B700[idx].b98.start = D_0069E1E0;
        D_0074B700[idx].b98.a = 0;
        D_0074B700[idx].f74 = -1;
        D_0074B700[idx].yD4.c = -1;
        D_0074B700[idx].yD4.b = -1;
        D_0074B700[idx].fE4 = z;
        D_0074B700[idx].xB8.d = z;
        D_0074B700[idx].yD4.a = -1;
        D_0074B700[idx].yD4.d = z;
        D_0074B700[idx].fD0 = z;
        D_0074B700[idx].xB8.a = z;
    }
}
