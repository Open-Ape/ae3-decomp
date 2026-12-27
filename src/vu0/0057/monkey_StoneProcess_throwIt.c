#include "common.h"

typedef struct { int first, second; } State;
typedef struct { s128 v[2]; } Name;
typedef struct { u8 pad[0x50]; u128 dir; } Body;
typedef struct { u8 pad[4]; void *owner; u8 pad8[0xC]; Body *body; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    State state;
    u8 pad10[8];
    char *param;
    u8 pad1C[4];
    u128 v20;
    f32 end;
    f32 event;
    f32 timer;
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
void MotionTriggers_construct(KeyTimes *, void *);
int monkeyBody_canShoot(Actor *);
Matrix Puppet_markMatrixByName(Body *, const void *);
void Puppet_setRate(Body *, u32, f32);
void *ThrownStone_create(Name *, void *, s128, u128, void *);

/* Adjusts the throwing motion and release time for playback speed, creates a stone if shooting is allowed and returns
 * 2 when the motion ends. */
int monkey_StoneProcess_throwIt(Action *p)
{
    f32 zero = 0.0f;
    Actor *actor = p->actor;
    f32 dt = game_pictureTime;
    Body *body = actor->body;

    if (p->timer < zero) {
        KeyTimes times;

        if (Puppet_setMotion(body, p->param + 0x60, 1, 0, zero))
            Puppet_applyMotions(body);
        p->end = Puppet_getMotionLength(body, 0, 0) / *(f32 *)(p->param + 0xE0);
        MotionTriggers_construct(&times, p->param + 0x60);
        p->event = times.times[0] / *(f32 *)(p->param + 0xE0);
        Puppet_setRate(body, 0, *(f32 *)(p->param + 0xE0));
        p->timer = zero;
    }
    if (monkeyBody_canShoot(actor) && p->event <= p->timer && p->timer < p->event + dt) {
        void *owner = actor->owner;
        Matrix matrix = Puppet_markMatrixByName(body, p->param + 0xA0);
        Name name;
        Vec t;

        name.v[0] = 0;
        name.v[1] = 0;

        /* matching device: set up t0 and a1 together after clearing the
         * name. Keep the data adjustment after the vector argument load. */
        register void *receiver asm("t0");
        register char *data asm("a1");
        asm("move %0,%2\n\tlw %1,%3"
            : "=r"(receiver), "=r"(data)
            : "r"(owner), "m"(p->param), "m"(name));
        asm("" : "+r"(data) : "r"(p->v20));
        data += 0xC0;

        t = __builtin_mips5900_vmulbc(15, matrix.m[0], unit, 1, matrix.m[0]);
        t = __builtin_mips5900_vmaddbc(15, t, matrix.m[1], unit, 2, t);
        t = __builtin_mips5900_vmaddbc(15, t, matrix.m[2], unit, 4, t);
        t = __builtin_mips5900_vmaddbc(15, t, matrix.m[3], unit, 8, t);
        ThrownStone_create(&name, data, (s128)t, p->v20, receiver);
    }
    p->timer += dt;
    return p->end <= p->timer ? 2 : 0;
}
