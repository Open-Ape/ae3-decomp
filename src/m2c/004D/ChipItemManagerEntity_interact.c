#include "common.h"

typedef struct {
    u8 pad0[0x180];
} Rec;

typedef struct {
    u8 pad0[0x74];
    Rec *recs;
    s16 *order;
    s32 count;
} ChipItemManagerEntity;

void func_004D45D8(Rec *);

void ChipItemManagerEntity_interact(ChipItemManagerEntity *m)
{
    s32 i;

    for (i = 0; i < m->count; i++) {
        func_004D45D8(&m->recs[m->order[i]]);
    }
}
