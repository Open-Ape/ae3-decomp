#ifndef GAME_MENUS_TITLE_FIELD_H
#define GAME_MENUS_TITLE_FIELD_H

#include "game/types.h"

struct Menu;

/* 0x1C bytes. Table of virtual functions: TitleField_vtable. */
typedef struct TitleField {
    const void *vtable;                 /* 0x00 */
    s8 unknown_4;                       /* 0x04 */
    u8 pad05[0x8 - 0x5];
    void *group;                        /* 0x08 */
    void *unknown_C;                    /* 0x0C */
    void *unknown_10;                   /* 0x10 */
    void *unknown_14;                   /* 0x14 */
    struct Menu *menu;                  /* 0x18: also obj */
} TitleField;

#endif
