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
extern const State D_00705400;
Matrix func_00277E6C(Body *, const Name *);
void func_00276234(void *, s128 *);
int func_00276B68(Body *, const Name *, int, int, f32);
void func_002767F4(Body *);
f32 func_002773D4(Body *, int, int);
Words func_00313194(Result *, Words);
void *func_00317A3C(const Name *);
void *func_0030C280(s32, s128, s32);
void func_003103A8(void *, int);
void func_00317EB4(Vec);
int func_003161B8(void *, int, u8, u8);
int func_00316174(void **, int);

int func_0055F3D4(Action *self, int arg)
{
    Work work;
    State copy, next;
    Actor *actor = self->actor;
    Body *body = actor->body;
    if (!self->task) {
        if (self->active) {
            work.key = D_007053A0;
            work.matrix = func_00277E6C(body, &work.key);
            func_00276234(body, &work.matrix.row[3]);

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
            if (func_00276B68(receiver, param, flags, mode, delay))
                func_002767F4(body);
            func_002773D4(body, 0, 0);
        }
        Vec position = body->pos;
        Vec direction = body->direction;
        f32 scale = self->active ? 1.0f : 10.0f;
        Vec delta = __builtin_mips5900_vmulf(15, direction, scale, direction);
        Vec point = __builtin_mips5900_vadd(15, position, delta, position);
        s128 value = (s128)func_00313194(&work.result, (Words)point);
        work.key = D_007053E0;
        Task *task = func_0030C280((s32)actor, value, (s32)func_00317A3C(&work.key));
        Task *old = self->task;
        if (old)
            old->vt->destroy(old);
        self->task = task;
        func_003103A8(actor, 2);
        func_00317EB4(body->pos);
    }
    if (func_003161B8(&self->task, arg, 0, 0)) {
        next = D_00705400;
        self->state.first = next.first;
        copy.first = next.first;
        self->state.second = next.second;
        copy.second = next.second;
        return func_00316174((void **)self, arg);
    }
    return 0;
}
