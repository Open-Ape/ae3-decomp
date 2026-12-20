#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Name { s128 a, b; };
/* Inferred from the timer and state tests and the color update. */
struct Object {
    u8 pad[0x58];
    s32 state;
    u8 gap5C[4];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8], disabled;
    u8 gap79[0x63];
    void *model;
    u8 gapE0[0x40];
    f32 dt;
    u8 gap124[0xF0];
    f32 alpha, time, target, rate;
};
extern "C" {
extern const char D_006C0FA8[];
extern f32 D_0072C744;
Name func_0035AB88(const char *);
void func_0026B1E0(void *, const Name &, s32, s128);
void func_0026AF80(void *, s32);
void func_0026AF54(void *, f32);
void func_0026AF28(void *, s128);
void func_004802C0(Object *);
void func_00104470(Object *, s32);

/* matching device: -fno-optimize-sibling-calls keeps one epilogue after the color update. */
void func_00480098(Object *p)
{
    D_0072C744 += p->dt * 0.1f;
    s128 offset = Pack(0.0f, D_0072C744, 0.0f, 0.0f);
    func_0026B1E0(p->model, func_0035AB88(D_006C0FA8), 0, offset);
    if (D_0072C744 >= 1.0f)
        D_0072C744 -= 1.0f;
    if (D_0072C744 <= -1.0f)
        D_0072C744 += 1.0f;
    switch (p->state) {
    case 1: {
        s32 step = -1;
        if (!p->disabled && !(p->timer > 0.0f))
            step = p->step;
        switch (step) {
        case 0:
            p->time = 0.5f;
            p->target = 1.0f;
            p->rate = (p->target - p->alpha) / p->time;
            func_00104470(p, 1);
            break;
        case 1:
            func_00104470(p, 1);
            p->timer = 0.5f;
            break;
        case 2:
            break;
        }
        break;
    }
    case 2:
        func_004802C0(p);
        break;
    }
    if (p->model) {
        func_0026AF80(p->model, 1);
        func_0026AF54(p->model, 1.0f);
        func_0026AF28(p->model, Pack(1.0f, 1.0f, 1.0f, p->alpha));
    }
}
}
