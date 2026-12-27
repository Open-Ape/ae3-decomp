/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"

typedef struct S_0020AFB0 {
    void *vt;
    struct S_0020AFB0 *self;
    s32 arr[256];
    s32 end;
} S_0020AFB0;

extern u8 EntityTable_vtable[];
extern S_0020AFB0 *D_00647A58;
extern s32 D_00647A5C;
extern s32 D_00647A60;

void *_Znwj(u32 size);
void fill_EntityPointers(s32 *first, s32 *last, const s32 *value);

void EntityTable_create(void)
{
    S_0020AFB0 *o = _Znwj(0x40C);
    s32 zero = 0;
    s32 *last;

    o->vt = EntityTable_vtable;
    last = &o->end;
    o->self = o;
    *last = -1;
    D_00647A58 = o;
    fill_EntityPointers(o->arr, last, &zero);
    D_00647A5C = (s32)o;
    D_00647A60++;
}
