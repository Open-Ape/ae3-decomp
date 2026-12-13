#include "common.h"
#define FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))

typedef void (*Callback)(void *);
extern void func_002CD984(void *);
extern void func_002CE180(void *);
extern u8 *D_00693CA8;
extern u8 *_Znwj(s32);
extern s32 func_002CE7CC(u8 *, int);
extern s32 func_002C5E84(s32, u8 *, s32, Callback, Callback);
extern void func_002D3480(void *);
extern void func_002D3644(void *);
extern u8 *D_00693CDC;
extern s32 func_002D38AC(u8 *, int);
extern void func_004D998C(void *, int);
extern void func_002D89D8(void *);
extern void func_002D8ED4(void *);
extern u8 *D_00693D20;
extern s32 func_002D93B8(u8 *);
extern s32 func_0042B320(u8 *, s32, s32);

/* On initialization failure the owner and every linked object receive the flag mask 0x06. */
static inline void mark_chain(u8 *object)
{
    u8 *node = FIELD(object, u8 *, 8);
    FIELD(object, s32, 0x10) |= 6;
    while (node) {
        FIELD(node, s32, 0x10) |= 6;
        node = FIELD(node, u8 *, 8);
    }
}

u8 *func_002CF078(s32 owner, const s128 *name, int arg) {
    u8 *object;

    object = _Znwj(0x2D0);
    FIELD(object, s32, 0x60) = 0;
    FIELD(object, s32, 0x2C8) = 0;
    func_002C5E84(owner, object, 0, func_002CD984, func_002CE180);
    if (object != 0) {
        FIELD(object, s32, 0x28C) = owner;
        FIELD(object, s128, 0x20) = name[0];
        FIELD(object, s128, 0x30) = name[1];
        if (func_002CE7CC(object, arg) < 0) {
            mark_chain(object);
        }
        D_00693CA8 = object;
    }
    return object;
}

u8 *func_002D3CCC(s32 owner, int arg) {
    u8 *object;

    object = _Znwj(0x114);
    FIELD(object, s32, 0x104) = 0;
    func_004D998C(object + 0x108, 0);
    func_004D998C(object + 0x10C, 0);
    func_004D998C(object + 0x110, 0);
    func_002C5E84(owner, object, 0, func_002D3480, func_002D3644);
    if (object != 0) {
        FIELD(object, s32, 0xD0) = owner;
        if (func_002D38AC(object, arg) < 0) {
            mark_chain(object);
        }
        D_00693CDC = object;
    }
    return object;
}

u8 *func_002D9818(s32 owner) {
    u8 *object;

    if (D_00693D20 != 0) return 0;
    object = _Znwj(0x1E0);
    func_0042B320(object, 0, 0x1E0);
    func_002C5E84(owner, object, 0, func_002D89D8, func_002D8ED4);
    if (object != 0) {
        FIELD(object, s32, 0x1B0) = owner;
        if (func_002D93B8(object) < 0) {
            mark_chain(object);
        }
        D_00693D20 = object;
    }
    return object;
}
