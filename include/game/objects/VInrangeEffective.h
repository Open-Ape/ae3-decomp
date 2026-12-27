#ifndef GAME_OBJECTS_VINRANGE_EFFECTIVE_H
#define GAME_OBJECTS_VINRANGE_EFFECTIVE_H

#include "game/types.h"

/* Table of virtual functions: VInrangeEffective_vtable. */
typedef struct VInrangeEffective {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0xC - 0x4];
    s32 unknown_C;                      /* 0x0C */
    u8 pad10[0x14 - 0x10];
    void *owner;                        /* 0x14 */
    u8 pad18[0x40 - 0x18];
    f32 time;                           /* 0x40 */
    u8 pad44[0x50 - 0x44];
    SimdVector unknown_50;              /* 0x50 */
} VInrangeEffective;

#endif
