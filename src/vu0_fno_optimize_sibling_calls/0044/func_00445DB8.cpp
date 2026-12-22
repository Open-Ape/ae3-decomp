#include "common.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the paired fades, three model calls and state changes. */
struct State {
    u8 pad[0x58];
    s32 current;
    u8 gap5C[4];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 disabled;
};

struct Fade { f32 value, duration, target, rate; };
struct Object {
#ifndef VERSION_SCPS_15096
    u8 pad[0x10];
#endif
    State state;
    u8 gap8C[0x64];
    void *model;
    u8 gapF4[12];
    s128 position;
#ifdef VERSION_SCPS_15096
    u8 gap110[0xE0];
#else
    u8 gap110[0x100];
#endif
    void *second, *third;
    u8 gap218[0x1740-0x218];
    u8 first[0x80], next[0x1BC4-0x17C0];
    Fade left;
    u8 gap1BD4[4];
    Fade right;
    u8 gap1BE8[0x1CE0-0x1BE8];
    u8 part[0x74];
    f32 initial;
    u8 gap1D58[4];
    f32 speed;
    u8 gap1D60[8];
    f32 threshold;
    u8 gap1D6C[0x1C];
    f32 low, high;
    u8 gap1D90[0x2080-0x1D90];
    f32 amount;
    u8 gap2084[0xC0];
    f32 rate;
    u8 gap2148[4];
    u8 active, done;
    u8 gap214E[0x12];
    s32 saved, choice;
};

typedef float Vec __attribute__((vector_size(16)));
struct Hit { u8 pad[0x2C]; bool blocked; } __attribute__((aligned(16)));

extern "C" {
extern const char D_006B82F0[], D_006B8530[];
extern u8 D_006B92E0[], D_006B92F0[], D_00698E48[];
void func_0010CD9C(void *);
void func_0010CD14(void *);
void func_001043E8(State *, s32, u8);
void func_00104470(State *, s32);
f32 func_001044B8(State *, s32);
void func_0010EFE0(void *, const char *);
void func_00449118(Object *);
void func_0010A744(void *, s32);
void func_0010A73C(void *, s32);
s32 func_00108640(s128, f32);
s32 func_001058DC(const void *);
s32 func_0036F508(void *, s32, s32);
void func_0044809C(Object *);
f32 func_001062DC(Vec);
s128 func_00108830();
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0029023C(Hit *, s128, s128, s32, s32, s32);
/* matching device: the definition is empty and declares no argument. Retail passes the hit record. */
void func_0044BEC0(Hit *);

/* matching device: -fno-optimize-sibling-calls keeps the common update and
 * -mvu0-use-vf1-vf31 enables the VU additions. */
void func_00445DB8(Object *p)
{
    p->active = 0;
    p->done = 0;
    s32 step = -1;
    if (!p->state.disabled && !(p->state.timer > 0.0f))
        step = p->state.step;
    switch (step) {
    case -1:
        break;
    case 0: {
        func_00104470(&p->state, 1);
        func_0010EFE0(p->model, D_006B82F0);
        func_0010EFE0(p->second, D_006B82F0);
        func_0010EFE0(p->third, D_006B82F0);
        /* Fade the left value to 1 in 4 seconds and the right value to 0 in half a second. */
        p->left.target = 0.0f;
        f32 target = p->left.target;
        f32 leftTime = 4.0f;
        p->left.duration = leftTime;
        p->right.target = target;
        p->left.target = 1.0f;
        p->left.rate = (1.0f - p->left.value) / leftTime;
        f32 rightTime = 0.5f;
        p->right.rate = -p->right.value / rightTime;
        p->right.duration = rightTime;
        func_0010CD14(p->first);
        func_0010CD9C(p->next);
        func_0010A744(p->part, 1);
        func_0010A73C(p->part, 1);
        break;
    }
    case 1: {
        p->rate = p->speed;
        s32 close = func_001062DC((Vec)p->position) < p->threshold;
        if (close & 0xff) {
            State *state = &p->state;
            func_0010EFE0(p->model, D_006B8530);
            func_0010EFE0(p->second, D_006B8530);
            func_0010EFE0(p->third, D_006B8530);
            p->amount = p->initial;
            func_001043E8(state, 4, 1);
            func_0010A744(p->part, 0);
            func_0010A73C(p->part, 0);
            break;
        }
        Hit hit;
        Vec raw = (Vec)func_00108830();
        Vec offset = (Vec)func_0044BD3C(0.0f, 10.0f, 0.0f, 0.0f);
        /* matching device: hold the first operand in vf3. */
        register Vec base asm("vf3") = raw;
        Vec end = __builtin_mips5900_vadd(15, base, offset, offset);
        /* matching device: move the endpoint to s0 at once, so that vf2 is free for the lift. */
        register Vec target asm("s0") = end;
        asm("" : "=r"(target) : "0"(end));
        f32 zero = 0.0f, height = 10.0f;
        /* matching device: keep both lanes in FPU registers until they are packed. */
        asm("" : "+f"(zero));
        asm("" : "+f"(height));
        Vec lift = (Vec)m2c_ee_vec4_bits(zero, height, zero, zero);
        Vec start = __builtin_mips5900_vadd(15, (Vec)p->position, lift, lift);
        func_0029023C(&hit, (s128)start, (s128)target, 0, 0, 0);
        bool clear = !hit.blocked;
        func_0044BEC0(&hit);
        if (clear) {
            f32 elapsed = func_001044B8(&p->state, 1);
            if (elapsed >= 0.2f) {
                s32 inRange = func_001062DC((Vec)p->position) < p->high && func_001062DC((Vec)p->position) > p->low;
                if (inRange & 0xff) {
                    /* matching device: keep the selected table in a0 across the branch. */
                    register const void *table asm("a0");
                    if (func_00108640(p->position, 0.5f))
                        table = D_006B92F0;
                    else
                        table = D_006B92E0;
                    s32 n = func_001058DC(table);
                    p->saved = p->state.current;
                    p->choice = func_0036F508(D_00698E48, 1, 3);
                    switch (n) {
                    case 0: func_001043E8(&p->state, 10, 1); return;
                    case 1: func_001043E8(&p->state, 12, 1); return;
                    case 2: func_001043E8(&p->state, 11, 1); return;
                    case 3: {
                        p->state.timer = 1.0f;
                        break;
                    }
                    }
                }
            }
        }
        func_00449118(p);
        break;
    }
    }
    func_0044809C(p);
}
}
