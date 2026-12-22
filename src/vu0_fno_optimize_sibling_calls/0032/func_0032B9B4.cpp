/* matching device: use VU0 for the planar distance and keep a common return after the stop call. */
#include "common.h"
#include "m2c_ee_packed.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x7E0];
    s32 mode;
};
struct Owner { u8 pad[4]; Body *body; };
struct Camera { u8 pad[0x34]; f32 zoom; };
struct Rig { u8 pad[0x148]; Camera *camera; };
struct Scene { u8 pad[8]; Rig *rig; };
struct Link { u8 pad[4]; Scene *scene; };
struct View { u8 pad[4]; Link *link; };
/* The position, heading, motion and two countdowns are inferred from the calls. */
struct Action {
    u8 pad[0x64];
    Owner *owner;
    View *view;
    u8 pad6C[0x14];
    s128 position;
    u8 pad90[0x2C];
    f32 height;
    u8 padC0[0x80];
    u8 heading[0x120];
    u8 motion[0x140];
    u64 serial;
    s32 delay, mode;
    u8 pad3B0[8];
    f32 state;
    u8 pad3BC[14];
    u8 busy, enabled, zoom;
    s32 time;
};

static inline bool skipClip(s32 mode)
{
    return (u32)mode - 3 < 3;
}

static inline s128 setY(s128 pos, f32 y)
{
    s128 lo;
    /* matching device: insert Y between X and the high pair. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(pos));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(pos, pos), lo);
}

static inline f32 length(Vec v)
{
    Vec p = __builtin_mips5900_vmul(15, v, v, v);
    p = __builtin_mips5900_vaddbc(11, p, p, 2, p);
    p = __builtin_mips5900_vaddbc(15, p, p, 4, p);
    f32 square;
    /* matching device: extract the low word of the XYZ sum. */
    asm("sll %0,%1,0" : "=r"(square) : "r"(p));
    return __builtin_sqrtf(square);
}
}

extern "C" {
extern f32 D_00635484, D_00635488;
extern u8 D_00698E48[];
extern u64 D_006A2F28;
extern const char D_0070C808[];
extern const f32 D_0070C814;
void *func_0020BA94();
void *func_0032176C();
s32 func_003439A0(Body *, s32);
s128 func_0034526C(Body *);
f32 func_0034522C(Body *);
void func_00331B0C(void *, s128, f32);
void func_00355A50(void *, s128, f32);
void func_0032A458(Action *, const char *, s32, s32, f32);
void func_0032B79C(Action *);
s128 func_0047DACC(s128, f32);
s32 func_0036F508(void *, s32, s32);
void func_0020C0F8(f32, f32, f32, f32);
f32 func_0057F63C(f32);
void func_003319A4(void *, s128, f32 (*)(f32), f32);

void func_0032B9B4(Action *self)
{
    if (self->mode == 1 || self->mode == 4) {
        Body *body = self->owner->body;
#ifdef VERSION_SCPS_15096
        if (self->enabled && func_003439A0(body, 4)) {
#else
        if (self->enabled && func_003439A0(body, 4) &&
            body->mode != 26 && body->mode != 37 && body->mode != 27 &&
            body->mode != 38 && body->mode != 28 && body->mode != 41 &&
            func_0020BA94() != func_0032176C()) {
#endif
            /* matching device: preserve the playback weight in f20 across the direction call. */
            register f32 weight asm("$f20") = func_0034522C(body);
            self->state = 0.0f;
            s128 direction = func_0034526C(body);
            f32 gain = 0.15f;
            /* matching device: keep the 80.0f limit address in t4 until the gain is read. */
            register const f32 *maxPtr asm("t4") = &D_0070C814;
            asm("" : "+r"(maxPtr));
            f32 limit = D_00635488 * *maxPtr;
            /* matching device: broadcast the product from f1 without overwriting the weight. */
            register f32 amount asm("$f1") = weight * gain;
            Vec factor = __builtin_mips5900_vpromotef(amount);
            Vec step = __builtin_mips5900_vmulbc(15, (Vec)direction, factor, 1, factor);
            /* matching device: keep f1 live through the vector multiply. */
            asm("" : "+j"(step) : "f"(amount));
            func_00331B0C(self->motion, (s128)step, limit);
            func_00355A50(self->heading, direction, 6.2831845f);
            if (!skipClip(self->mode) && !self->busy)
                func_0032A458(self, D_0070C808, 6, 0, 1.0f);
            f32 zoom = self->zoom ? 2.0f : 1.0f;
            self->view->link->scene->rig->camera->zoom = zoom;
            if (self->mode == 1) {
                --self->delay;
                if (self->delay != 0) {
                    if (self->delay > 0)
                        goto range;
                }
                {
                    /* matching device: let the serial increment reuse the loaded register. */
                    register u64 serial asm("t7") = D_006A2F28;
                    asm("" : "+r"(serial));
                    u64 previous = serial;
                    serial++;
                    D_006A2F28 = serial;
                    self->serial = previous;
                    self->delay = (s32)(D_00635484 * 8.499998f * 0.016666666f);
                    func_0032B79C(self);
                }
            }
range:
            s128 pos = setY(body->position, body->height);
            /* matching device: finish the height insertion before passing the second position. */
            asm("" : "+r"(pos));
            f32 impulse = 0.0f;
            f32 height = self->height;
            s128 point = func_0047DACC(self->position, height);
            /* matching device: keep the zero in a saved register during the position call. */
            asm("" : "+f"(impulse));
            Vec delta = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)point, (Vec)point);
            f32 distance = length((Vec)setY((s128)delta, impulse));
            /* matching device: retain the zero until the distance has been reduced. */
            asm("" : "+f"(impulse) : "f"(distance));
            if (distance < 40.0f && func_0036F508(D_00698E48, 0, 10) == 1) {
                f32 zero = impulse;
                f32 falloff;
                /* matching device: keep the clamp next to the subtraction. */
                asm("max.s %0,%1,%2" : "=f"(falloff) : "f"(distance - 10.0f), "f"(impulse));
                f32 mag = 40.0f - falloff;
                impulse = mag * -0.009999999f;
                func_0020C0F8(impulse, 1.5f, 0.85f, zero);
                /* matching device: hold the impulse in a saved register across the call. */
                asm volatile("" : : "f"(impulse));
            }
            self->time = (s32)(D_00635484 * 12.499998f * 0.016666666f);
            return;
        }
        if (--self->time == 0)
            self->enabled = 0;
    }
    func_003319A4(self->motion, 0, func_0057F63C, 0.5f);
}
}
