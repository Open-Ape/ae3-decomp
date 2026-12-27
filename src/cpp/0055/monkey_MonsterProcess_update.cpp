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
extern f32 game_pictureTime;
int TriggerWatch_isOn(void *);
f32 fastCos(f32);
f32 getMonkeyScale();
/* matching device: the matched definition names only the first argument. */
void Puppet_setTint(Body *, s128, f32);
int monkeyProcess_update(void *, int);
/* matching device: the result is declared as int. */
int MonkeyEntity_create(void *, s128, s128, int, int, int, int);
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
    return getMonkeyScale() * fastExp(weight * amount);
}

/* Moves the giant monkey along its path each frame; once its trigger is on, lets it blink and shrink for three
 * seconds, then replaces it by a normal monkey. */
extern "C" int monkey_MonsterProcess_update(Action *self, int arg)
{
    Actor *actor = self->actor;
    Body *body = actor->body;
    int result = 0;
    if (self->child) {
        if (TriggerWatch_isOn(self->mover)) {
            self->time += game_pictureTime;
            if (self->time < self->duration) {
                f32 t = self->time / self->duration;
                if (t < 0.5f) {
                    f32 wave = fastCos(t * 12.566371f);
                    Puppet_setTint(body, vector(4.0f, 4.0f, 4.0f, 1.0f), square((1.0f - wave) * 0.5f));
                }
                f32 one = 1.0f;
                f32 w = 0.0f;
                f32 fade = one - (one - fastCos(t * 3.14159274f)) * 0.5f;
                f32 scale = grow(self->weight, fade);
                body->scale = vector(scale, scale, scale, w);
            } else {
                s128 direction = body->direction;
                MonkeyEntity_create(actor->spawner + 0x20, body->position, direction, 0, 0, 0, 0);
                return 2;
            }
        }
        result = monkeyProcess_update(self->child, arg);
    }
    return result;
}
