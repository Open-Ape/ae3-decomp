#include "common.h"

struct Source {
    virtual void f0();
    virtual void f1();
    virtual u128 Get();
};

struct Obj {
    u8 pad0[0x8C];
    Source *src;
    u8 pad90[0x220 - 0x90];
    s32 f220;
    s32 f224;
    u8 pad228[8];
    f32 f230;
    f32 f234;
    f32 f238;
    u8 pad23C[0x410 - 0x23C];
    u128 f410;
    bool f420;
};

/* When requested by the camera interface, stops the current yaw interpolation and suspends automatic turning, or
 * releases the anchor to allow it again. */
extern "C" void PlayerCameraBase_holdYaw(Obj *o, bool on)
{
    if (on) {
        o->f410 = o->src->Get();
        o->f420 = true;
        o->f238 = o->f230;
        o->f234 = o->f230;
        o->f224 = 0;
        o->f220 = 0;
    } else {
        o->f420 = false;
    }
}
