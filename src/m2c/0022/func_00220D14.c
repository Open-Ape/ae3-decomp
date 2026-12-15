#include "common.h"

typedef struct {
    s32 unk0;
    s32 id;
    u8 pad[0x30];
} E_00220D14;

typedef struct {
    u8 pad[0xC];
    s32 count;
    E_00220D14 *items;
} S_00220D14;

s32 func_00220D14(S_00220D14 *p, s32 id)
{
    s32 r = -1;
    s32 i;

    for (i = 0; i < p->count; i++) {
        if (p->items[i].id == id) {
            r = i;
            break;
        }
    }
    return r;
}
