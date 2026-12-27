#ifndef GAME_ENEMIES_ENTITY_VISITOR_H
#define GAME_ENEMIES_ENTITY_VISITOR_H

#include "game/types.h"

/* Table of virtual functions: EntityVisitor_vtable.A derived class
 * begins with EntityVisitor_FIELDS. */
#define EntityVisitor_FIELDS \
    const void *vtable;                 /* 0x00 */ \
    s32 unknown_4;                      /* 0x04 */ \
    s32 unknown_8;                      /* 0x08 */ \
    s32 unknown_C;                      /* 0x0C */ \
    u8 pad10[0x1C - 0x10]; \
    s32 unknown_1C;                     /* 0x1C */

typedef struct EntityVisitor {
    EntityVisitor_FIELDS
} EntityVisitor;

#endif
