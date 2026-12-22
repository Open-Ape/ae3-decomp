#include "common.h"
#include "m2c_ee_packed.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Body {
    u8 pad[0x40];
    s128 position, direction;
    u8 pad60[0x20];
    s128 scale;
};
struct Actor { u8 pad[8]; u8 *spawner; u8 padC[8]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    void *child;
    u8 padC[0x10];
    u8 mover[8];
    f32 weight, duration, time;
};

extern "C" {
extern f32 D_00635488;
int func_00314B14(void *);
f32 func_0036DBF4(f32);
f32 func_00271EAC();
/* matching device: the matched definition names only the first argument. */
void func_00276240(Body *, s128, f32);
int func_00316174(void *, int);
/* matching device: the result is declared as int. */
int func_00315A0C(void *, s128, s128, int, int, int, int);
}

static inline s128 vector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 uniform(f32 s, f32 w) { return vector(s, s, s, w); }

/* Fast approximation of exp: the integer result is read as float bits. */
static inline f32 fastExp(f32 x)
{
    f32 r = x * 12102203.0f + 1065353216.0f;
    /* matching device: the converted word stays in the FPU register. */
    asm("cvt.w.s %0,%0" : "+f"(r));
    return r;
}

static inline f32 square(f32 x) { return x * x; }

static inline f32 grow(f32 weight, f32 amount)
{
    return func_00271EAC() * fastExp(weight * amount);
}

extern "C" int func_0055FA5C(Action *self, int arg)
{
    Actor *actor = self->actor;
    Body *body = actor->body;
    int result = 0;
    if (self->child) {
        if (func_00314B14(self->mover)) {
            self->time += D_00635488;
            if (self->time < self->duration) {
                f32 t = self->time / self->duration;
                if (t < 0.5f) {
                    f32 wave = func_0036DBF4(t * 12.566371f);
                    func_00276240(body, vector(4.0f, 4.0f, 4.0f, 1.0f), square((1.0f - wave) * 0.5f));
                }
                f32 one = 1.0f;
                f32 w = 0.0f;
                f32 fade = one - (one - func_0036DBF4(t * 3.14159274f)) * 0.5f;
                f32 scale = grow(self->weight, fade);
                body->scale = vector(scale, scale, scale, w);
            } else {
                s128 direction = body->direction;
                func_00315A0C(actor->spawner + 0x20, body->position, direction, 0, 0, 0, 0);
                return 2;
            }
        }
        result = func_00316174(self->child, arg);
    }
    return result;
}
