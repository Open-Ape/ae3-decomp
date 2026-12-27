#include "common.h"
#include "cinema_clock.h"

typedef struct Ent_001168A8 {
    f32 x;
    f32 unk4;
    s32 unk8;
    f32 unkC;
    s32 unk10;
    f32 unk14;
} Ent_001168A8;
typedef struct Obj_001168A8 { u8 pad[0x64]; Ent_001168A8 *ents[2]; } Obj_001168A8;

extern "C" void bzero(void *, unsigned);

/* Empties the recording of one actor: in every frame it stands still at its standard place, 30 units beside the next
 * actor. */
extern "C" void castKeeper_clearTrack(Obj_001168A8 *self, s32 k)
{
    s32 i;
    /* matching device: preserve index and base across bzero. */
    s32 index = k;
    register Obj_001168A8 *base asm("s2") = self;
    __asm__("" : "+r"(base));
    bzero(self->ents[k], D_006A59F8->frames * 24);
    i = 0;
    goto test;
body:
    base->ents[index][i].unk8 = 0;
    base->ents[index][i].x = index * 30 - 45;
    base->ents[index][i].unk4 = -50.0f;
    base->ents[index][i].unkC = 1.0f;
    i++;
test:
    if (i < D_006A59F8->frames) {
        goto body;
    }
}
