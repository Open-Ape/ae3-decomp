#include "common.h"

struct UiGroup;

struct Digits {
    UiGroup *group;
    s32 x4;
    f32 alpha;
    s32 frame;
    s32 ids[5];
    s32 values[5];
    bool done[5];
};

extern "C" {
void func_0038D9CC(UiGroup *, s32);
/* matching device: the next two definitions take the group address as s32. */
void func_0038EFC8(UiGroup *, f32);
void func_0038F028(UiGroup *, s32, f32);
}

/* Start one digit every six frames; each follows the running value until it reaches its own, then stays there. */
extern "C" void func_004EDD58(Digits *d)
{
    func_0038D9CC(d->group, 8);
    func_0038EFC8(d->group, d->alpha);
    for (s32 i = 0; i < 5; i++) {
        if (d->frame >= i * 6) {
            if (d->done[i])
                func_0038F028(d->group, d->ids[i], (f32)d->values[i]);
            else if (d->alpha == (f32)d->values[i])
                d->done[i] = true;
            else
                func_0038F028(d->group, d->ids[i], d->alpha);
        }
    }
    d->frame++;
}
