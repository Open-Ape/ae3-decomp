/* matching device: -mvu0-use-vf1-vf31 for the particle offset, -mno-check-zero-division for the timer
 * remainder and -fforce-addr for the scalar constants. */
#include "m2c_ee_packed.h"
#include "mmi.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name {
    s128 a, b;
    bool empty() const { return EQ128_ZERO(a) && EQ128_ZERO(b); }
};
struct Effect { u8 pad[0x40]; s128 scale; };
struct Callback { void (**vt)(Callback *, s32); };
struct Object {
    u8 pad0[0x30];
    Vec position;
    u8 pad40[0x1C];
    Callback callback;
    bool disabled;
    u8 pad61[0x150 - 0x61];
    Name spawn;
    u8 pad170[0x24];
    f32 rate;
    s32 remaining;
    u8 pad19C[0x2B0 - 0x19C];
    f32 time, phase;
    u8 pad2B8[0x18];
    f32 angle;
    u8 pad2D4[0x20];
    s32 state;
    f32 speed, step, goal;
    s32 ticks;
    f32 targetStep;
    u8 pad30C[4];
    bool boost;
    u8 pad311[0xB];
    f32 flash;
    s32 delay;
    bool done;
    u8 pad325[3];
    f32 height;
    bool reset;
    u8 pad32D[0x3A0 - 0x32D];
    void *child;
    u8 pad3A4[0xC];
    u8 status;
};

extern "C" {
extern char D_00717198[], D_00717248[];
extern u8 D_00698E48[];
void func_0037A738(f32 *, f32);
s32 func_005CDE50(Object *, f32 *);
f32 func_0036F548(void *, f32, f32);
f32 func_0036F4D4(void *);
f32 func_0036DBF4(f32);
f32 func_0036DA14(f32);
void func_0035AB88(Name *, const char *);
Vec func_00359D08();
void func_00165578(u16 *, const Name *, Vec);
Effect *func_001652A8(u16 *);
void *func_00315A0C(const Name *, Vec, s128, s32, s32, s32, s32);
void func_00377EE0(u8 *);
}

extern "C" void func_005CD9B4(Object *p)
{
    u16 handle[2];
    Name name;
    if (p->reset) {
        p->reset = false;
        func_0037A738(&p->time, 1.4f);
    } else {
        func_0037A738(&p->time, p->speed);
    }
    if (p->boost && p->remaining > 0)
        p->speed *= 4.0f;
    if (!p->reset)
        func_0037A738(&p->phase, p->step);

    switch (p->state) {
    case 0:
        p->step = 0;
        p->speed -= p->speed * 0.0333333313f;
        if (func_005CDE50(p, &p->goal)) {
            p->state = 1;
            p->ticks = 0;
            p->targetStep = 5.0f;
        } else if (p->remaining <= 0) {
            p->state = 2;
            p->delay = 0;
        }
        break;
    case 1:
        p->ticks++;
        p->step += (p->targetStep - p->step) * 0.333333313f;
        if (p->ticks % 60 == 0)
            p->targetStep = func_0036F548(D_00698E48, -3.0f, 3.0f);
        p->speed += p->rate * (p->goal - p->speed) * 0.099999994f;
        if (func_0036F4D4(D_00698E48) < 0.01f)
            p->flash = 0.3f;
        if (p->height > 2.0f && !(p->ticks & 127)) {
            func_0035AB88(&name, D_00717248);
            func_00165578(handle, &name, p->position);
            func_001652A8(handle)->scale = m2c_ee_vec4_bits(5, 5, 5, 1);
        }
        if (p->remaining <= 0) {
            p->state = 2;
            p->delay = 0;
        }
        break;
    case 2:
        p->delay++;
        if (p->delay > 30 && p->delay < 200 && !(p->delay & 15)) {
            func_0035AB88(&name, D_00717198);
            /* Keep the position packed across the random offset call. */
            s128 point = (s128)p->position;
            Vec offset = func_00359D08();
            Vec pos = (Vec)point;
            offset = __builtin_mips5900_vmul(15, offset, (Vec)m2c_ee_vec4_bits(15, 15, 13, 0), offset);
            Vec sum = __builtin_mips5900_vadd(15, pos, offset, offset);
            func_00165578(handle, &name, sum);
            func_001652A8(handle)->scale = m2c_ee_vec4_bits(2, 2, 2, 1);
        }
        if (p->delay == 230) {
            func_0035AB88(&name, D_00717198);
            func_00165578(handle, &name, p->position);
            func_001652A8(handle)->scale = m2c_ee_vec4_bits(5, 5, 5, 1);
            p->state = 3;
        }
        break;
    case 3:
        if (!p->child && !p->spawn.empty()) {
            f32 y = 0.0f;
            f32 x = func_0036DBF4(p->angle);
            f32 z = func_0036DA14(p->angle);
            p->child = func_00315A0C(&p->spawn, p->position, m2c_ee_vec4_bits(x, y, z, 1), 0, 0, 0, 0);
            func_00377EE0(&p->status);
        }
        Callback *callback = &p->callback;
        if (!p->disabled)
            callback->vt[0](callback, 1);
        p->done = true;
        break;
    }
}
