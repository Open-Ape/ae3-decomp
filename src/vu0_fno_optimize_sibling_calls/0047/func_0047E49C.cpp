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

/* Inferred from the timer test and the vector interpolation fields. */
struct Object {
    u8 pad[0x60];
    s32 step;
    u8 gap[8];
    f32 timer;
    u8 gap70[4];
    const char *name;
    u8 disabled;
    u8 gap79[0x67];
    void *handle;
    u8 gapE4[0x4C];
    u8 part[0x110];
    Vec pos;
    f32 duration;
    s128 target;
    Vec velocity;
};

/* matching device: -mvu0-use-vf1-vf31 enables vector math. */
static inline void Move(Object *p, f32 y, f32 time)
{
    s128 target = Pack(0.0f, y, 0.0f, 0.0f);
    p->target = target;
    p->duration = time;
    Vec delta = __builtin_mips5900_vsub(15, (Vec)target, p->pos, (Vec)target);
    p->velocity = __builtin_mips5900_vmulf(15, delta, 1.0f / time, delta);
}

extern "C" {
extern const char D_006BFE30[];
extern f32 D_006310C0;
extern bool D_0072DDE4;
void func_0010EFE0(void *, const char *);
void func_00104470(Object *, s32);
void func_0010CD14(void *);
void func_001043E8(Object *, s32, s32);

/* matching device: -fno-optimize-sibling-calls keeps the common exit. */
void func_0047E49C(Object *p)
{
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0: {
        func_0010EFE0(p->handle, D_006BFE30);
        func_00104470(p, 1);
        p->disabled = 1;
        p->name = 0;
        if (!D_0072DDE4)
            func_0010CD14(p->part);
        /* matching device: share the zero word in t7 and pack the target before setting the guard. */
        register f32 zero asm("t7") = 0.0f;
        Vec pos = p->pos;
        s128 target = Pack(zero, D_006310C0, zero, zero);
        D_0072DDE4 = true;
        p->target = target;
        p->duration = 0.5f;
        Vec delta = __builtin_mips5900_vsub(15, (Vec)target, pos, (Vec)target);
        p->velocity = __builtin_mips5900_vmulf(15, delta, 2.0f, delta);
        break;
    }
    case 1:
        func_00104470(p, 1);
        p->timer = 0.2f;
        break;
    case 2:
        Move(p, -30.0f, 0.6f);
        func_00104470(p, 1);
        p->timer = 4.0f;
        break;
    case 3:
        Move(p, 0.0f, 1.0f);
        func_00104470(p, 1);
        p->timer = 1.0f;
        break;
    case 4:
        func_001043E8(p, 1, 1);
        break;
    }
}
}
