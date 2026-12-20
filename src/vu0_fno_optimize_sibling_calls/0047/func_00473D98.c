#include "common.h"

/* Inferred from the state and timer tests common to these handlers. */
typedef struct {
    u8 pad[0x58];
    s32 state;
    s32 previous;
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[4];
    s32 elapsed;
    u8 disabled;
    u8 gap79[2], active;
    f32 scale;
    u8 gap80[12];
    f32 start, rate;
    u8 gap94[0x4C];
    void *handle;
    u8 gapE4[12];
    s128 pos, direction;
    u8 gap110[0x4A4];
    f32 base;
    u8 gap5B8[0x38];
    u8 *owner;
    u8 gap5F4[0x90];
    f32 height;
    u8 gap688[0xD1C];
    u8 flags[4];
    s32 values[3];
} Object;

extern const char D_006BE9E0[], D_006BE570[], D_006BE590[];
void func_0010CD64(void *, f32);
void func_0010D080(void *, s128);
void func_0027651C(void *, s32);
void func_0010CD9C(void *);
void func_0010EFE0(void *, const char *);
void func_00104470(Object *, s32);

s32 func_0047439C(Object *, s32);
void func_001043E8(Object *, s32, u8);

/* matching device: -mvu0-use-vf1-vf31 enables the scaled direction update. */
typedef float Vec __attribute__((vector_size(16)));

/* matching device: -fno-optimize-sibling-calls retains the common return. */
void func_00473D98(Object *p)
{
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0: {
        p->flags[3] = p->flags[2] = p->flags[1] = p->flags[0] = 0;
        p->values[2] = p->values[1] = p->values[0] = 0;
        func_0010CD9C(p->owner + 0x540);
        func_0010CD9C(p->owner + 0x620);
        if (p->height < 0.0f) {
            func_0010EFE0(p->handle, D_006BE9E0);
            func_0010CD64(p->owner + 0x2830, 0.9f);
        } else {
            func_0010EFE0(p->handle, D_006BE570);
            func_0010CD64(p->owner + 0x2830, 0.46f);
        }
        func_00104470(p, 1);
        p->disabled = 1;
        p->elapsed = 0;
        func_0010CD64(p->owner + 0x700, 0.46f);
        Vec dir = (Vec)p->direction;
        Vec offset = __builtin_mips5900_vmulf(15, dir, 25.0f, dir);
        Vec pos = (Vec)p->pos;
        func_0010D080(p->owner + 0x700, (s128)__builtin_mips5900_vsub(15, pos, offset, pos));
        p->active = 0;
        break;
    }
    case 1:
        if (p->height < 0.0f)
            func_001043E8(p, 1, 1);
        else {
            func_00104470(p, 1);
            p->timer = 0.5f;
        }
        break;
    case 2:
        func_0010EFE0(p->handle, D_006BE590);
        func_00104470(p, 1);
        p->start = p->base;
        p->scale = p->start + 0.4f;
        p->rate = 0.2f;
        p->active = 1;
        p->timer = 2.0f;
        break;
    case 3:
        func_00104470(p, 1);
        p->disabled = 1;
        p->elapsed = 0;
        break;
    case 4:
        func_0027651C(p->handle, 1);
        if (p->previous == 11) {
            s32 next, i;
            for (i = 0; i < 5; ++i) {
                next = func_0047439C(p, 0);
                if (next != 11)
                    break;
            }
            p->scale = 2.0f;
            func_001043E8(p, next, 1);
        } else {
            func_001043E8(p, 11, 1);
        }
        break;
    case 5:
        func_001043E8(p, 1, 1);
        break;
    }
}
