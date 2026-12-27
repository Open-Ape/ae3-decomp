#include "common.h"
#define FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))

typedef void (*Callback)(void *);
extern void mgsCodecScreen_update(void *);
extern void mgsCodecScreen_delete(void *);
extern u8 *D_00693CA8;
extern u8 *_Znwj(s32);
extern s32 mgsCodecScreen_initialize(u8 *, int);
extern s32 mgsTasks_add(s32, u8 *, s32, Callback, Callback);
extern void mgsSpecialScreen_update(void *);
extern void mgsSpecialScreen_delete(void *);
extern u8 *D_00693CDC;
extern s32 mgsSpecialScreen_initialize(u8 *, int);
extern void Reference_set(void *, int);
extern void mgsTitleMenu_update(void *);
extern void mgsTitleMenu_delete(void *);
extern u8 *D_00693D20;
extern s32 mgsTitleMenu_initialize(u8 *);
extern s32 memset(u8 *, s32, s32);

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

/* Makes the screen for radio calls, whose texts come from the named file; the title, the call scene and the pause menu
 * each make one. */
u8 *mgsCodecScreen_create(s32 owner, const s128 *name, int arg) {
    u8 *object;

    object = _Znwj(0x2D0);
    FIELD(object, s32, 0x60) = 0;
    FIELD(object, s32, 0x2C8) = 0;
    mgsTasks_add(owner, object, 0, mgsCodecScreen_update, mgsCodecScreen_delete);
    if (object != 0) {
        FIELD(object, s32, 0x28C) = owner;
        FIELD(object, s128, 0x20) = name[0];
        FIELD(object, s128, 0x30) = name[1];
        if (mgsCodecScreen_initialize(object, arg) < 0) {
            mark_chain(object);
        }
        D_00693CA8 = object;
    }
    return object;
}

/* Makes the screen with results and extras as a task that waits until it is opened, for the title or for the ending of
 * the mini game. */
u8 *mgsSpecialScreen_create(s32 owner, int arg) {
    u8 *object;

    object = _Znwj(0x114);
    FIELD(object, s32, 0x104) = 0;
    Reference_set(object + 0x108, 0);
    Reference_set(object + 0x10C, 0);
    Reference_set(object + 0x110, 0);
    mgsTasks_add(owner, object, 0, mgsSpecialScreen_update, mgsSpecialScreen_delete);
    if (object != 0) {
        FIELD(object, s32, 0xD0) = owner;
        if (mgsSpecialScreen_initialize(object, arg) < 0) {
            mark_chain(object);
        }
        D_00693CDC = object;
    }
    return object;
}

/* Makes the menu of the title as part of a list of screens, unless there is one already; if loading fails it is marked
 * for removal. */
u8 *mgsTitleMenu_create(s32 owner) {
    u8 *object;

    if (D_00693D20 != 0) return 0;
    object = _Znwj(0x1E0);
    memset(object, 0, 0x1E0);
    mgsTasks_add(owner, object, 0, mgsTitleMenu_update, mgsTitleMenu_delete);
    if (object != 0) {
        FIELD(object, s32, 0x1B0) = owner;
        if (mgsTitleMenu_initialize(object) < 0) {
            mark_chain(object);
        }
        D_00693D20 = object;
    }
    return object;
}
