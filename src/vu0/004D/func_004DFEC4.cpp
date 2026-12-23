#include "common.h"

/* matching device: use the VU0 register file for scaling and translation. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Layout inferred from the four model pointers and parallel arrays with strides 4 and 16. */
struct Model { u8 pad[0x40]; s128 pos; };
struct Group {
    u8 pad[0x7B0];
    Model *models[4];
    u8 gap[0x20];
    f32 angles[4];
    Vec targets[4];
    u8 pad830[0x11];
    u8 active;
};

extern "C" {
extern f32 D_00635484;
void func_00276234(void *, s128 *);
f32 func_00276580(Model *);
void func_00276598(Model *, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_004E00BC(Group *, s128, Vec, f32, f32);

static inline Vec Direction(f32 x, f32 z)
{
    Words xy, zw;
    f32 zero = 0.0f;
    /* matching device: pair X and zero without numeric conversion. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(zero), "r"(x));
    /* matching device: keep the Z pair separate from the input scalar registers. */
    asm("ppacw %0,%1,%2" : "=&r"(zw) : "r"(zero), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

void func_004DFEC4(Group *p)
{
    if (!p->active)
        return;
    for (s32 i = 0; i < 4; i++) {
        if (!p->models[i])
            continue;
        f32 &angle = p->angles[i];
        angle -= 6.2831855f / (D_00635484 * 4.0f);
        if (angle >= 3.1415927f)
            angle -= 6.2831855f;
        if (angle <= -3.1415927f)
            angle += 6.2831855f;

        f32 targetX = func_0036DA14(angle);
        f32 targetZ = func_0036DBF4(angle) * 0.5f;
        Vec target = Direction(targetX, targetZ);
        p->targets[i] = __builtin_mips5900_vmulf(15, target, 18.0f, target);
        f32 heading = func_00276580(p->models[i]);
        heading = func_004E00BC(p, p->models[i]->pos, p->targets[i], heading,
                                6.2831855f / (D_00635484 * 0.5f));
        func_00276598(p->models[i], heading);

        s128 origin = p->models[i]->pos;
        /* matching device: copy the starting point to the output slot before both calls. */
        s128 pos = origin;
        f32 forwardX = func_0036DA14(heading);
        f32 forwardZ = func_0036DBF4(heading);
        Vec step = Direction(forwardX, forwardZ);
        step = __builtin_mips5900_vmulf(15, step, 0.35f, step);
        pos = (s128)__builtin_mips5900_vadd(15, (Vec)origin, step, step);
        func_00276234(p->models[i], &pos);
    }
}
}
