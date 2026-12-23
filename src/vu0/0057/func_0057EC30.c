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
extern f32 D_00635488;
int func_00276B68(Body *, void *, int, int, f32);
void func_002767F4(Body *);
f32 func_002773D4(Body *, int, int);
void func_00313D6C(KeyTimes *, void *);
int func_00318304(Actor *);
Matrix func_00277E6C(Body *, const void *);
void func_00277118(Body *, u32, f32);
void *StoneEntity_006AEA10_create(Name *, void *, s128, u128, void *);

int func_0057EC30(Action *p)
{
    f32 zero = 0.0f;
    Actor *actor = p->actor;
    f32 dt = D_00635488;
    Body *body = actor->body;

    if (p->timer < zero) {
        KeyTimes times;

        if (func_00276B68(body, p->param + 0x60, 1, 0, zero))
            func_002767F4(body);
        p->end = func_002773D4(body, 0, 0) / *(f32 *)(p->param + 0xE0);
        func_00313D6C(&times, p->param + 0x60);
        p->event = times.times[0] / *(f32 *)(p->param + 0xE0);
        func_00277118(body, 0, *(f32 *)(p->param + 0xE0));
        p->timer = zero;
    }
    if (func_00318304(actor) && p->event <= p->timer && p->timer < p->event + dt) {
        void *owner = actor->owner;
        Matrix matrix = func_00277E6C(body, p->param + 0xA0);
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
        StoneEntity_006AEA10_create(&name, data, (s128)t, p->v20, receiver);
    }
    p->timer += dt;
    return p->end <= p->timer ? 2 : 0;
}
