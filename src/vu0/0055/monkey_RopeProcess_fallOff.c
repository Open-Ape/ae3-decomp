/* matching device: enable VU0 arithmetic with -mvu0-use-vf1-vf31. */
#include "common.h"

/* Layouts inferred from the state, task and matrix accesses. */

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef struct { s32 first, second; } State;
typedef struct { s128 v[2]; } Name;
typedef struct { s128 row[4]; } Matrix;
typedef struct { Words point; void *object; } Result;
typedef struct { u8 pad[0x40]; Vec pos, direction; } Body;
typedef struct { u8 pad[0x14]; Body *body; } Actor;
typedef struct Task Task;
struct Task { struct { void *unused; void (*destroy)(Task *); } *vt; };
typedef struct {
    void *vt;
    Actor *actor;
    State state;
    Task *task;
    u8 pad[4];
    u8 active;
} Action;
typedef struct {
    Matrix matrix;
    Name key;
    Result result;
} Work;

extern const Name D_007053A0, D_007053C0, D_007053E0;
extern const State monkey_RopeProcess_Step_ActNormally;
Matrix Puppet_markMatrixByName(Body *, const Name *);
void Puppet_setPosition(void *, s128 *);
int Puppet_setMotion(Body *, const Name *, int, int, f32);
void Puppet_applyMotions(Body *);
f32 Puppet_getMotionLength(Body *, int, int);
Words MonkeyGround_findFarBelow(Result *, Words);
void *monkeyJump_find(const Name *);
void *monkeyProcess_createJump(s32, s128, s32);
void monkeyBody_setMood(void *, int);
void monkey_playHurtSounds(Vec);
int monkeyTask_update(void *, int, u8, u8);
int monkeyProcess_update(void **, int);

/* Step after a hit or, for ROPE2, after the capture of the partner: the monkey cries out and falls to the ground, then
 * behaves normally. */
int monkey_RopeProcess_fallOff(Action *self, int arg)
{
    Work work;
    State copy, next;
    Actor *actor = self->actor;
    Body *body = actor->body;
    if (!self->task) {
        if (self->active) {
            work.key = D_007053A0;
            work.matrix = Puppet_markMatrixByName(body, &work.key);
            Puppet_setPosition(body, &work.matrix.row[3]);

            /* matching device: bind the five arguments in call order before storing the name. */
            register f32 delay asm("$f12") = 0.0f;
            register Name *param asm("a1") = &work.key;
            register Body *receiver asm("a0") = body;
            register int flags asm("a2") = 0;
            register int mode asm("a3") = 0;
            s128 lo = D_007053C0.v[0];
            s128 hi = D_007053C0.v[1];
            /* matching device: keep both halves live until the argument registers are ready. */
            __asm__("" : "+r"(lo), "+r"(hi)
                        : "f"(delay), "r"(param), "r"(receiver), "r"(flags), "r"(mode));
            work.key.v[0] = lo;
            work.key.v[1] = hi;
            if (Puppet_setMotion(receiver, param, flags, mode, delay))
                Puppet_applyMotions(body);
            Puppet_getMotionLength(body, 0, 0);
        }
        Vec position = body->pos;
        Vec direction = body->direction;
        f32 scale = self->active ? 1.0f : 10.0f;
        Vec delta = __builtin_mips5900_vmulf(15, direction, scale, direction);
        Vec point = __builtin_mips5900_vadd(15, position, delta, position);
        s128 value = (s128)MonkeyGround_findFarBelow(&work.result, (Words)point);
        work.key = D_007053E0;
        Task *task = monkeyProcess_createJump((s32)actor, value, (s32)monkeyJump_find(&work.key));
        Task *old = self->task;
        if (old)
            old->vt->destroy(old);
        self->task = task;
        monkeyBody_setMood(actor, 2);
        monkey_playHurtSounds(body->pos);
    }
    if (monkeyTask_update(&self->task, arg, 0, 0)) {
        next = monkey_RopeProcess_Step_ActNormally;
        self->state.first = next.first;
        copy.first = next.first;
        self->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update((void **)self, arg);
    }
    return 0;
}
