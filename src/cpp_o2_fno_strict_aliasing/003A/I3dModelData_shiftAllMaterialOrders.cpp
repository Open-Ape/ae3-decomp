#include "common.h"

typedef struct {
    f32 *value;
    u8 pad[0xC];
} Track;

typedef struct {
    u32 pad0;
    u32 count;
    Track *tracks;
} TrackSet;

typedef struct {
    u8 pad[8];
    TrackSet *set;
} Anim;

typedef struct {
    u8 pad[0x10];
    Anim anim;
} Obj;

/* Changes the value that decides the drawing order of all materials of a model by the same amount. No caller in the
 * game. */
extern "C" s32 I3dModelData_shiftAllMaterialOrders(Obj *o, f32 add)
{
    Anim *a = &o->anim;
    u32 i;

    u32 n = (a->set->count << 8) >> 8;

    for (i = 0; i < n; i++) {
        Track *t = &a->set->tracks[i];
        f32 *v = t->value;
        if (v != NULL)
            *v += add;
    }
    return 0;
}
