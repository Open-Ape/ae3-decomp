/* Returns the position of the current target of D_00693A58 (zero if none); on the way it starts the
   effect D_006FA6B0 at that position, first resetting a negative timer to 60. */
#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};

struct Target {
    s128 pos;
    u8 pad10[0x1C];
    s32 timer;
};

struct Owner {
    u8 pad[0x60];
    Target *target;
};

extern "C" {
extern Owner *D_00693A58;
extern char D_006FA6B0[];
int sound_playAt(const Name &, s128, int, int, int, int, int, f32);

s128 mgsItems_refuseCurrent()
{
    /* matching device: reserve two additional quadwords in the local frame. */
    u128 slots[2];
    Target *result;
    Owner *owner = D_00693A58;
    if (!owner) {
        return 0;
    }
    Target *target = owner->target;
    if (target) {
        if (target->timer < 0) {
            target->timer = 60;
        }
        Name name(D_006FA6B0);
        sound_playAt(name, owner->target->pos, 64, 64, 0, 0, 0, 1.0f);
    }
    target = D_00693A58->target;
    result = target;
    if (!result) {
        return 0;
    }
    return result->pos;
}
}
