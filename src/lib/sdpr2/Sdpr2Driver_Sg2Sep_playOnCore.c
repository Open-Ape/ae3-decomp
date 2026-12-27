#include "common.h"

extern s32 D_00746E28;
extern s32 D_0069DB90[];
extern s32 Sg2SepSetForceDsp(s32, s32, s32, s32, s32);
extern s32 Sg2SepSetParam(s32, s32, s32, s32);

s32 Sdpr2Driver_Sg2Sep_playOnCore(s32 a, s32 b, s32 c, s32 p0, s32 p1, s32 p2, s32 p3, s32 dsp)
{
    s32 id = Sg2SepSetForceDsp(a, b, c, D_00746E28, D_0069DB90[dsp]);

    if (id >= 0) {
        Sg2SepSetParam(id, 4, 0x40, 0);
        Sg2SepSetParam(id, 0x400, p0, p1);
        Sg2SepSetParam(id, 0x80, p2, p3);
    }
    return id;
}
