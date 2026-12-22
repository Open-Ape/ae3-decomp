#include "common.h"

struct Name { u128 a, b; };
struct Fade { u8 first; f32 time; };
extern "C" {
extern f32 D_00635488;
extern s32 D_006354CC, D_006496FC;
extern Name D_006E4AA0;
void func_0026CD6C(f32);
s32 func_00362178(const Name &);
s32 func_0026CC60();
void func_0026CCF0(f32);
}

extern "C" s32 func_004E9278(Fade *p)
{
    f32 duration = 6.0f;
    if (!p->first)
        duration = 3.0f;
    if (p->time == 0.0f) {
        func_0026CD6C(0.2f);
#ifdef VERSION_SCPS_15096
        if (!p->first) {
            Name n = D_006E4AA0;
            func_00362178(n);
        }
#else
        if (!p->first && D_006354CC != 14) {
            Name n = D_006E4AA0;
            func_00362178(n);
        }
#endif
    }
    p->time += D_00635488;
    if (p->time < 2.0f)
        return 1;
    if (p->time < duration + 0.2f) {
        if (D_006496FC & 2)
            p->time = duration + 0.2f;
        return 1;
    }
    if (p->time < duration + 0.4f) {
        if (!func_0026CC60())
            func_0026CCF0(0.2f);
        return 1;
    }
    if (p->first) {
        if (p->time < duration + 0.65f)
            return 1;
        return 0;
    }
    return func_0026CC60();
}
