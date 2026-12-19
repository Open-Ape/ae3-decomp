#include "common.h"

typedef struct {
    u8 pad[8];
    u16 kind;
    u16 index;
    u8 padC[4];
} Entry0052C958;

typedef struct {
    u8 pad[0x1C];
    s32 stateA[8];
    s32 stateB[8];
} State0052C958;

typedef struct {
    u8 pad[8];
    s32 count;
    u8 padC[0xA4];
    s32 xB0;
    u8 padB4[0x4C];
    u8 hidden[0x204];
    s32 first304;
    s32 first308;
    s32 x30C;
    s32 x310;
    s32 x314;
    s32 x318;
    u8 any31C;
} Menu0052C958;

extern Entry0052C958 D_00692288[];
extern State0052C958 D_00649910;

/* State word at byte offset off of entry index; the byte-offset form keeps the table base first in the add. */
#define STATE_WORD(st, index, off) (*(s32 *)((u8 *)(st) + ((index) << 2) + (off)))

/* Mark which entries are available and pick the first available one of each kind. */
void func_0052C958(Menu0052C958 *m) {
    s32 i;
    State0052C958 *st = &D_00649910;
    for (i = 0; i < m->count; i++) {
        if (D_00692288[i].kind != 0) {
            if (STATE_WORD(st, D_00692288[i].index, 0x1C) == 2) {
                m->any31C = 1;
                if (m->first308 < 0) m->first308 = i;
            } else {
                m->hidden[i] = 0;
            }
        } else {
            if (STATE_WORD(st, D_00692288[i].index, 0x3C) == 2) {
                if (m->first304 < 0) m->first304 = i;
            } else {
                m->hidden[i] = 0;
            }
        }
    }
    if (m->first308 < 0) m->first308 = 8;
    if (m->first304 < 0) m->first304 = 0;
    m->xB0 = m->first304;
    m->x30C = m->first304 * 10 + 25;
    m->x314 = m->first308 * 10 - 55;
}
