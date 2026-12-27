#include "common.h"

typedef struct {
    u8 pad[8];
    u16 count;
    u8 padA[2];
    u8 on;
} Channel;

typedef struct {
    Channel *ch;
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

/* Counts up the version of every material that is marked as changed, so that its stored drawing packets are not used
 * again; called after overrides. */
extern "C" s32 I3dModelData_renewChangedMaterials(Obj *o)
{
    Anim *a = &o->anim;
    s32 i;
    s32 n = (a->set->count << 8) >> 8;

    for (i = 0; i < n; i++) {
        Track *t = &a->set->tracks[i];
        Channel *c = t->ch;
        if (c->on)
            c->count++;
    }
    return 0;
}
