#ifndef GAME_SCRIPTS_TRAVEL_DEMO_PART_H
#define GAME_SCRIPTS_TRAVEL_DEMO_PART_H

#include "game/types.h"

/* Table of virtual functions: TravelDemoPart_vtable. */
typedef struct TravelDemoPart {
    const void *vtable;                 /* 0x00 */
    char *unknown_4;                    /* 0x04 */
    u8 pad08[0x9 - 0x8];
    s8 unknown_9;                       /* 0x09 */
    u8 pad0A[0x1C - 0xA];
    s32 unknown_1C;                     /* 0x1C */
} TravelDemoPart;

#endif
