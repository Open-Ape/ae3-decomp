#ifndef GAME_OBJECTS_WAITINGFORGETOUT_H
#define GAME_OBJECTS_WAITINGFORGETOUT_H

#include "game/types.h"

/* Table of virtual functions: WaitingForGetOut_vtable. */
typedef struct WaitingForGetOut {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x14 - 0x4];
    void *owner;                        /* 0x14 */
    u8 pad18[0x40 - 0x18];
    s32 count;                          /* 0x40 */
    s32 index;                          /* 0x44 */
    u8 pad48[0x50 - 0x48];
    SimdVector origin;                  /* 0x50 */
    SimdVector position;                /* 0x60 */
    SimdVector target;                  /* 0x70 */
    u8 hold;                            /* 0x80 */
} WaitingForGetOut;

#endif
