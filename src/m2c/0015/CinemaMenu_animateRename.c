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

extern s32 windowManager;
extern Entry D_006349C8[], D_00633EE0[];
extern Entry30 D_00633C18[];
extern f32 D_00633EA0[];

s32 CinemaMenu_getItemIndex(Obj *, s32);
State *CinemaMenu_getItem(Obj *, s32);
s32 operator_new(s32);
s32 WindowManager_construct(s32);
s32 WindowManager_setTextPlace(s32, s32, Vec4);
f32 WindowManager_setTextOpacity(s32, s32, f32);
s32 Layout_setFlags(s32, s32);
s32 Layout_setOffset(s32, f32, f32);
void Layout_setOpacity(s32, f32, u8);

static inline s32 getMgr(void) {
    if (windowManager == 0) {
        s32 p = operator_new(0x1000);
        WindowManager_construct(p);
        windowManager = p;
    }
    return windowManager;
}

/* Passing entries as a pointer keeps the address live across the manager
 * lookup. Expand the two table references at their original use sites. */
#define UPDATE_ENTRY(fn, group, entries) \
void fn(Obj *obj, f32 scale) { \
    s32 idx = CinemaMenu_getItemIndex(obj, group); \
    State *st = CinemaMenu_getItem(obj, group); \
    s32 mgr = getMgr(); \
    s32 i; \
 \
    for (i = 0; i < 1; i++) { \
        Entry *e = &entries[i]; \
        WindowManager_setTextPlace(mgr, e->f4C, mkvec(D_00633C18[idx].f28 + 0.05f, e->f44 + 0.5f - 0.02f, 1.0f, 1.0f)); \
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
        WindowManager_setTextOpacity(mgr, entries[i].f4C, entries[i].f50 * scale); \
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
        Layout_setFlags(e->f40, 0xC); \
        Layout_setOffset(e->f40, D_00633C18[idx].f28 - 0.51f, e->f44); \
        Layout_setOpacity(e->f40, scale, 0); \
    } \
}

UPDATE_ENTRY(CinemaMenu_animateRename, 5, D_006349C8)
UPDATE_ENTRY(CinemaMenu_animateScreening, 0, D_00633EE0)
