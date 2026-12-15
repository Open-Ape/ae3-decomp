#include "common.h"

extern "C" f32 D_00635488;

static inline void Decay(f32 &t)
{
    if (t == 0.0f) {
        return;
    }
    if (t < 0.0f) {
        t += D_00635488;
        if (0.0f < t) {
            t = 0.0f;
        }
    } else {
        f32 zero = 0.0f;
        t = zero >? (t - D_00635488);
    }
}

struct Obj_001B8D04 {
    u8 pad0[0x10];
    void *model;
    u8 pad14[0x3E8 - 0x14];
    f32 tiltX;
    f32 tiltY;
    u8 pad3F0[0x10];
    u8 sub[4];
};

extern "C" {
void func_002782E0(void *m) throw();
void func_001B9144(Obj_001B8D04 *o, s32 v) throw();
void func_0017D92C(void *p) throw();
}

extern "C" s32 func_001B8D04(Obj_001B8D04 *self)
{
    func_002782E0(self->model);
    Decay(self->tiltX);
    Decay(self->tiltY);
    func_001B9144(self, 1);
    func_0017D92C(self->sub);
    return 0;
}
