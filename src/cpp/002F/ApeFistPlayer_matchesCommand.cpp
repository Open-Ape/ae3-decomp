#include "common.h"

/* One command: the wanted stick directions, and which of them follow the side the actor faces. */
struct Command {
    s32 type;
    f32 wanted[4];
    bool swapped;
    bool mirrored[4];
    u8 pad19[0xB];
};

struct Pad {
    u8 pad0[0x23C];
    f32 facing;
    u8 pad240[0x2D38 - 0x240];
    f32 trigger[4];
};

extern Command D_00695FE0[];

/* Tells whether the stick pushes of this step match a command; 2.0 means that any value is accepted. */
extern "C" s32 ApeFistPlayer_matchesCommand(Pad *self, s32 index)
{
    f32 wanted[4];

    for (s32 i = 0; i < 4; i++) {
        wanted[i] = D_00695FE0[index].wanted[i];
        if (wanted[i] != 2.0f && D_00695FE0[index].mirrored[i])
            wanted[i] *= self->facing;
    }
    if (D_00695FE0[index].swapped && self->facing == -1.0f) {
        f32 t = wanted[0];
        wanted[0] = wanted[2];
        wanted[2] = t;
        t = wanted[1];
        wanted[1] = wanted[3];
        wanted[3] = t;
    }
    s32 matched = 1;
    for (s32 i = 0; i < 4; i++) {
        if (wanted[i] != 2.0f && wanted[i] != self->trigger[i]) {
            matched = 0;
            break;
        }
    }
    return matched;
}
