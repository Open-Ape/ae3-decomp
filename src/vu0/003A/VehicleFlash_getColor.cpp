#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Entry {
    s128 value;
    s128 pad;
};

struct Fade {
    s32 mode;
    s32 enabled;
    f32 time;
    s32 pad0C;
    s32 index;
    f32 scale;
    f32 duration;
};

extern "C" {
extern Entry D_0069A080[];
extern f32 D_0071FEE8;
extern f32 D_0071FEEC;
extern f32 D_0071FEF0;
f32 fastSin(f32 x);
s32 VehicleFlash_getColor(Fade *fade, s128 *out, f32 *scale);
}

/* matching device: packs each float pair from the low words. */
static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w) {
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* Gives the color and strength with which the model is tinted in this frame, returns 0 if there is no flash. */
s32 VehicleFlash_getColor(Fade *fade, s128 *out, f32 *scale) {
    s32 active = 0;
    if (fade->enabled) {
        switch (fade->mode) {
        case 2:
            *scale = fade->scale;
            *out = D_0069A080[fade->index].value;
            active = 1;
            break;
        case 1:
            *out = MakeVec4(1.0f, 0.0f, 0.0f, 1.0f);
            *scale = fade->scale * (fastSin(fade->time / fade->duration * 6.283184f + -1.570796f) + 1.0f) * 0.5f;
            active = 1;
            break;
        }
    }
    __asm__(""); /* matching device: empty barrier, keeps the epilogue out of the mode 2 branch delay slot. */
    return active;
}
