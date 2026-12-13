#include "common.h"

typedef u128 Vec4;

/* 1.0f as raw bits: retail builds the constant in a GPR (lui 0x3f80) and shares it with the e->f50 store below. */
#define ONE_BITS 0x3F800000

/* Packs {x, y, 1.0f, 1.0f} into one 128-bit register with three ppacw (z and w are always 1.0f here). */
static inline Vec4 mkvec(f32 x, f32 y, f32 z, f32 w) {
    Vec4 hi, lo, r;
    __asm__("ppacw %0, %1, %2" : "=r"(hi) : "r"(ONE_BITS), "r"(ONE_BITS));
    __asm__("ppacw %0, %1, %2" : "=r"(lo) : "r"(y), "r"(x));
    __asm__("ppacw %0, %1, %2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

typedef struct {
    u8 pad0[0x40];
    s32 f40;
    f32 f44;
    u8 pad48[4];
    s32 f4C;
    f32 f50;
} Entry; /* 0x54 */

typedef struct {
    u8 pad0[0x28];
    f32 f28;
    u8 pad2C[4];
} Entry30; /* 0x30 */

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[4];
    u8 f2C;
} State;

typedef struct {
    u8 pad0[0x17C];
    u8 f17C;
} Obj;

extern s32 D_006A5B08;
extern Entry D_006349C8[], D_00633EE0[];
extern Entry30 D_00633C18[];
extern f32 D_00633EA0[];

s32 func_001531D4(Obj *, s32);
State *func_001524C0(Obj *, s32);
s32 func_0041B800(s32);
s32 func_0038ADB4(s32);
s32 func_0038BC98(s32, s32, Vec4);
s32 func_0038BB7C(s32, s32, f32);
s32 func_0038D9CC(s32, s32);
s32 func_0038EBB8(s32, f32, f32);
s32 func_0038DBF8(s32, s32, f32);

static inline s32 getMgr(void) {
    if (D_006A5B08 == 0) {
        s32 p = func_0041B800(0x1000);
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    return D_006A5B08;
}

/* Passing entries as a pointer keeps the address live across the manager
 * lookup. Expand the two table references at their original use sites. */
#define UPDATE_ENTRY(fn, group, entries) \
void fn(Obj *obj, f32 scale) { \
    s32 idx = func_001531D4(obj, group); \
    State *st = func_001524C0(obj, group); \
    s32 mgr = getMgr(); \
    s32 i; \
 \
    for (i = 0; i < 1; i++) { \
        Entry *e = &entries[i]; \
        func_0038BC98(mgr, e->f4C, mkvec(D_00633C18[idx].f28 + 0.05f, e->f44 + 0.5f - 0.02f, 1.0f, 1.0f)); \
        if (i == st->f24 && !obj->f17C) { \
            if (0.84f <= e->f50) { \
                *(s32 *)&e->f50 = ONE_BITS; /* 1.0f */ \
            } else { \
                e->f50 = e->f50 + 0.16f; \
            } \
        } else { \
            if (entries[i].f50 <= 0.16f) { \
                entries[i].f50 = 0.0f; \
            } else { \
                entries[i].f50 = entries[i].f50 - 0.16f; \
            } \
        } \
        func_0038BB7C(mgr, entries[i].f4C, entries[i].f50 * scale); \
    } \
 \
    if (scale <= 0.0f) { \
        return; \
    } \
 \
    for (i = 0; i < 1; i++) { \
        s32 k = i - st->f24 + 3; \
        Entry *e; \
        if (k <= 0) { \
            k = 0; \
        } else if (k >= 7) { \
            k = 7; \
        } \
        if (st->f2C) { \
            entries[i].f44 = entries[i].f44 + (D_00633EA0[k] - entries[i].f44) * 0.16f; \
        } else { \
            entries[i].f44 = entries[i].f44 - (entries[i].f44 - D_00633EA0[k]) * 0.16f; \
        } \
        e = &entries[i]; \
        func_0038D9CC(e->f40, 0xC); \
        func_0038EBB8(e->f40, D_00633C18[idx].f28 - 0.51f, e->f44); \
        func_0038DBF8(e->f40, 0, scale); \
    } \
}

UPDATE_ENTRY(func_00156D5C, 5, D_006349C8)
UPDATE_ENTRY(func_001534E8, 0, D_00633EE0)
