#ifndef GAME_GAME_MONKEY_MAP_READER_H
#define GAME_GAME_MONKEY_MAP_READER_H

#include "game/types.h"

/* Table of virtual functions: MonkeyMapReader_vtable. */
typedef struct MonkeyMapReader {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x10 - 0x4];
    SimdOctaword name;                  /* 0x10 */
    SimdOctaword unknown_30;            /* 0x30 */
    void *begin;                        /* 0x50: also entries, start */
    void *end;                          /* 0x54 */
    void *cap;                          /* 0x58: also limit */
} MonkeyMapReader;

#endif
