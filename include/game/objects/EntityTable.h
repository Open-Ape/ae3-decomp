#ifndef GAME_OBJECTS_ENTITYTABLE_H
#define GAME_OBJECTS_ENTITYTABLE_H

#include "game/types.h"

/* 0x40C bytes. Table of virtual functions: EntityTable_vtable. */
typedef struct EntityTable {
    const void *vtable;                 /* 0x00 */
    s32 unknown_4;                      /* 0x04 */
    void *entries[256];                 /* 0x08: also objs */
    u32 unknown_408;                    /* 0x408 */
} EntityTable;

#endif
