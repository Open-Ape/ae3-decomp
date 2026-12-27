/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector operations. */
#include "common.h"

/* Layouts inferred from the timer fields and the animation calls. */
typedef struct { s128 v[2]; } Name;
typedef struct Body Body;
typedef struct {
    void *vt;
    s32 owner;
    u8 pad08[0xC];
    Body *body;
    u8 pad18[8];
    char *handle;
    u8 pad24[0x2E];
    _Bool active;
} Actor;
typedef struct {
    void *vt;
    Actor *actor;
    u8 pad08[0x10];
    u8 *param;
    f32 start, step, end, timer;
    s32 frame;
} Action;
typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec m[4]; } Matrix;
typedef struct { f32 times[8]; s32 count; } KeyTimes;
/* matching device: VU constant register */
register Vec unit asm("vf0");
extern f32 game_pictureTime;
int Puppet_setMotion(Body *, void *, int, int, f32);
void Puppet_applyMotions(Body *);
f32 Puppet_getMotionLength(Body *, int, int);
void MotionTriggers_construct(KeyTimes *, s32);
int monkeyBody_canShoot(Actor *);
Matrix Puppet_markMatrixByName(Body *, const void *);
void Puppet_setRate(Body *, u32, f32);
int senses_getEnemy(char *);
int getPlayer(void);
void *Missile_create(s32, s32, s128, s128, s32, s32);

s32 monkey_MissileProcess_launch(Action *p)
{
    Actor *actor = p->actor;
    Body *body = actor->body;
    char *handle = actor->handle;
    f32 frame;
    KeyTimes times;

    if (p->timer < 0.0f) {
        actor->active = 1;
        if (Puppet_setMotion(body, p->param + 0x60, 1, 0, 0.0f))
            Puppet_applyMotions(body);
        p->end = Puppet_getMotionLength(body, 0, 0) * 0.5f;
        Puppet_setRate(body, 0, 2.0f);
        p->timer = 0.0f;
        MotionTriggers_construct(&times, (s32)(p->param + 0x60));
        p->start = times.times[0] * 0.5f;
        p->step = (times.times[1] * 0.5f - p->start) / *(f32 *)(p->param + 0xE4);
    }

    frame = (f32)p->frame;
    if (p->start + frame * p->step < p->timer && frame < *(f32 *)(p->param + 0xE4)) {
        /* matching device: start in vf1 so the two masks need no extra vector move. */
        register Vec up asm("vf1") = unit;
        if (monkeyBody_canShoot(actor)) {
            s32 owner = actor->owner;
            /* The first mask writes xzw. The second defines y before the full vector is read. */
            up = __builtin_mips5900_vsub(13, unit, unit, up);
            up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
            s128 direction = (s128)up;
            Matrix matrix = Puppet_markMatrixByName(body, p->param + 0xA0);
            Name name;
            Vec t = unit, out = unit;
            name.v[0] = 0;
            name.v[1] = 0;
            u8 *data = p->param + 0xC0;

            t = __builtin_mips5900_vmulbc(15, matrix.m[0], unit, 1, t);
            t = __builtin_mips5900_vmaddbc(15, t, matrix.m[1], unit, 2, t);
            t = __builtin_mips5900_vmaddbc(15, t, matrix.m[2], unit, 4, t);
            out = __builtin_mips5900_vmaddbc(15, t, matrix.m[3], unit, 8, out);
            /* matching device: leave vf1 for the last column and produce the result in vf2. */
            __asm__("" : "+j"(out) : : "vf1");
            s128 point = (s128)out;
            s32 address = (s32)&name;
            s32 id = senses_getEnemy(handle) ? senses_getEnemy(handle) : getPlayer();
            /* matching device: place the name address in a0 before the other call arguments. */
            register s32 key asm("a0") = address;
            /* matching device: preserve the name register through the barrier. */
            __asm__("" : "+r"(key));
            Missile_create(key, (s32)data, point, direction, id, owner);
        }
        p->frame++;
    }
    p->timer += game_pictureTime;
    return p->end <= p->timer ? 2 : 0;
}
