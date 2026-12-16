/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"

struct Res_0023C9CC {
    virtual void v0();
    virtual void Release() throw();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual f32 Value() throw();
};

struct Ref_0023C9CC {
    Res_0023C9CC *p;
    ~Ref_0023C9CC()
    {
        if (p) {
            p->Release();
        }
    }
};

extern "C" void func_0025F5DC(Ref_0023C9CC *, s32) throw();

struct Player {
    s32 x, y, z, pad, id;
    u8 pad14[0x1C];
    f32 time;
    u8 pad34[0x1C];
    s32 mode;
    f32 delta;
};

extern "C" f32 func_0023C9CC(Player *p)
{
    f32 t = p->time;
    if (p->mode) {
        t += p->delta;
        Ref_0023C9CC ref;
        func_0025F5DC(&ref, p->id);
        f32 duration = ref.p->Value();
        /* matching device: share the floating zero for both boundary cases. */
        f32 zero = 0;
        if (duration == zero) {
            t = zero;
        } else if (duration < t) {
            if (p->mode == 1)
                t -= duration;
            else
                t = duration;
        } else if (t < zero) {
            if (p->mode == 1)
                t += duration;
            else
                t = zero;
        }
        p->z = 0;
        p->time = t;
        p->x = 0;
        p->y = 0;
    }
    return t;
}
