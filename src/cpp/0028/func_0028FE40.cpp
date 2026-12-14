// func_0028FE40 and func_0028FFB0: constructor (base-object and complete-object copies) of a timed dispatcher
// query with an optional radius: without radius it runs the timed query of func_00290120, otherwise the swept one.
// (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

struct Profile {
    s32 average;
    s64 total;
    s32 samples;
    s32 calls;
    s64 start;
};

extern "C" {
extern Profile D_00772728;
extern void **D_00691FD4;
extern s64 GetTimerSystemTime(void);
extern s8 func_00244674(void **object, u128 a, u128 b, void *out0, void *out1, void *out2, void *out3, void *out4,
                        u8 mask, s32 c, u8 d);
extern s8 func_002446AC(void **object, u128 a, u128 b, f32 radius, void *out0, void *out1, void *out2, void *out3,
                        void *out4, u8 mask, s32 c, u8 d);
}

static inline void ProfileBegin()
{
    D_00772728.start = GetTimerSystemTime();
}

static inline void ProfileEnd()
{
    D_00772728.total += GetTimerSystemTime() - D_00772728.start;
    D_00772728.samples++;
    if (D_00772728.samples == 100) {
        D_00772728.average = D_00772728.total / 100;
        D_00772728.total = 0;
        D_00772728.samples = 0;
    }
    D_00772728.calls++;
}

struct B_0028FE40 {
    u128 f00;
    u128 f10;
    s32 f20;
    s32 f24;
    s32 f28;
    s8 found;
    B_0028FE40(u128 a, u128 b, f32 radius, s32 c, s32 shift, u8 d);
};

B_0028FE40::B_0028FE40(u128 a, u128 b, f32 radius, s32 c, s32 shift, u8 d)
{
    if (radius <= 0.0f) {
        ProfileBegin();
        found = func_00244674(D_00691FD4, a, b, &f00, &f10, &f20, &f24, &f28, 1 << shift, c, d);
        ProfileEnd();
    } else {
        found = func_002446AC(D_00691FD4, a, b, radius, &f00, &f10, &f20, &f24, &f28, 1 << shift, c, d);
    }
}
