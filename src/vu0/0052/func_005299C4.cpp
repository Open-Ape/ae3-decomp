/* matching device: -mvu0-use-vf1-vf31 enables the vector subtraction. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Pad {
    u32 held;
    u32 pressed;
    f32 x, y;
};

/* The cursor handle keeps its current offset from the centre. */
struct StickCursor {
    void *model;
    f32 x, y;
};

extern "C" {
extern bool D_00635548;
extern Pad D_006496F8;
extern f32 D_0072D4C0, D_0072D4C4;
f32 atan2f(f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_0038D9CC(void *, s32);
void func_0038EBB8(void *, f32, f32);
f32 func_004748AC(v4sf, v4sf);
s32 func_005299C4(StickCursor *self);
}

static inline bool Held(const Pad *pad, u32 mask)
{
    return pad->held & mask;
}

static inline v4sf Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the low float words in pairs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

static inline f32 Length(v4sf v)
{
    return __builtin_sqrtf(func_004748AC(v, v));
}

/* Moves halfway to the target until both agree to two decimals. */
/* matching device: retail expands both axes in place. */
static inline __attribute__((always_inline)) void Approach(f32 &value, f32 target)
{
    if ((s32)(value * 100.0f) == (s32)(target * 100.0f))
        value = target;
    else if (value < target)
        value = value + (target - value) * 0.5f;
    else if (value > target)
        value = value - (value - target) * 0.5f;
}

s32 func_005299C4(StickCursor *self)
{
    const Pad *pad = &D_006496F8;

    if (!D_00635548) {
        D_0072D4C4 = pad->x;
        D_0072D4C0 = pad->y;
        if (Held(pad, 4) && Held(pad, 0x10)) {
            D_0072D4C0 = D_0072D4C4 = -1.0f;
        } else if (Held(pad, 4) && Held(pad, 0x20)) {
            D_0072D4C4 = 1.0f;
            D_0072D4C0 = -1.0f;
        } else if (Held(pad, 8) && Held(pad, 0x10)) {
            D_0072D4C4 = -1.0f;
            D_0072D4C0 = 1.0f;
        } else if (Held(pad, 8) && Held(pad, 0x20)) {
            D_0072D4C0 = D_0072D4C4 = 1.0f;
        } else if (Held(pad, 4)) {
            D_0072D4C4 = 0.0f;
            D_0072D4C0 = -1.0f;
        } else if (Held(pad, 8)) {
            D_0072D4C4 = 0.0f;
            D_0072D4C0 = 1.0f;
        } else if (Held(pad, 0x10)) {
            D_0072D4C4 = -1.0f;
            D_0072D4C0 = 0.0f;
        } else if (Held(pad, 0x20)) {
            D_0072D4C4 = 1.0f;
            D_0072D4C0 = 0.0f;
        }
    }

    v4sf centre = Pack(0.0f, 0.0f, 0.0f, 0.0f);
    v4sf stick = Pack(D_0072D4C4, D_0072D4C0, 0.0f, 0.0f);
    f32 length = Length(__builtin_mips5900_vsub(15, centre, stick, stick));
    s32 slot = 0;
    f32 angle = 0.0f;
    f32 direction = atan2f(-D_0072D4C4, -D_0072D4C0);
    f32 step = 0.785398185f;
    direction += 3.14159274f;
    for (s32 i = 0; i < 8; i++) {
        if (5.89048624f - step * i <= direction) {
            if (i == 0) {
                angle = 0.0f;
                slot = 0;
            } else {
                slot = i;
                angle = step * (8 - i);
            }
            break;
        }
    }
    direction += 3.14159274f;
    if (direction <= 0.3925f)
        slot = 4;
    else if (direction <= 0.785f)
        slot = 3;
    else if (direction <= 1.1775f)
        slot = 3;
    else if (direction <= 1.57f)
        slot = 2;
    else if (direction <= 1.9625f)
        slot = 2;
    else if (direction <= 2.355f)
        slot = 1;
    else if (direction <= 2.7475f)
        slot = 1;
    else if (direction <= 3.14f)
        slot = 0;
    else if (direction <= 3.5325f)
        slot = 0;
    else if (direction <= 3.925f)
        slot = 7;
    else if (direction <= 4.3175f)
        slot = 7;
    else if (direction <= 4.71f)
        slot = 6;
    else if (direction <= 5.1025f)
        slot = 6;
    else if (direction <= 5.495f)
        slot = 5;
    else if (direction <= 5.8875f)
        slot = 5;
    else if (direction <= 6.28f)
        slot = 4;

    f32 x, y;
    if (length >= 1.0f) {
        f32 sine = func_0036DA14(angle);
        f32 cosine = func_0036DBF4(angle);
        x = sine * 0.21f;
        y = cosine * 0.28f;
    } else {
        slot = -1;
        x = D_0072D4C4 * 0.21f;
        y = D_0072D4C0 * 0.28f;
    }
    Approach(self->x, x);
    Approach(self->y, y);
    func_0038D9CC(self->model, 8);
    func_0038EBB8(self->model, self->x, self->y);
    return slot;
}
