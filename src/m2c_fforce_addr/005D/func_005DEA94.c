/* matching device: -fforce-addr keeps the call argument separate from the object address. */
#include "common.h"
#include "mmi.h"

/* The object holds a pointer to the receiver of a slot-six float query. */
typedef struct Target Target;
struct Target {
    f32 (**vt)(Target *);
};

void func_0037A6DC(f32 *, f32);
f32 func_0037A6E4(f32 *);
void func_0037A738(f32 *, f32);
f32 func_0037A75C(f32 *, f32, f32);
void func_0037D93C(void *, const char *);
void *func_005DE660(void *);
extern const char D_007189A0[];

/* matching device: extract the low float from the returned vector in place. */
static inline f32 GetX(s128 x)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "0"(x));
    return f;
}

void func_005DEA94(u8 *self)
{
    f32 value;
    f32 before;
    f32 *pair = (f32 *)(self + 0x12C);
    s32 empty = 0;
    Target *target;

    if (EQ128_ZERO(*(s128 *)(self + 0x100)))
        empty = EQ128_ZERO(*(s128 *)(self + 0x110)) != 0;
    if ((u8)empty) {
        func_0037A738(pair, pair[1]);
        before = *pair;
        target = **(Target ***)(self + 0x124);
        func_0037A75C(pair, 0.0f, target->vt[6](target));
        if (func_0037A6E4(pair) == 0.0f && pair[1] < 0.0f) {
            pair[1] = 0.0f;
            func_0037D93C(self + 0x1D0, D_007189A0);
        }
        if (before != *(f32 *)(self + 0x12C))
            *(f32 *)(self + 0x130) = -*(f32 *)(self + 0x130);
    } else {
        void *source = func_005DE660(self);
        func_0037A6DC(&value, GetX(*(s128 *)(source + 0x80)));
        *pair = value;
    }
}
