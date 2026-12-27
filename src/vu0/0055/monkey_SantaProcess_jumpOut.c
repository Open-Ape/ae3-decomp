#include "common.h"

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    void *task;
} Action10;


typedef float Vec __attribute__((vector_size(16)));

typedef struct { s128 lo,hi; } Name;
typedef int Words __attribute__((vector_size(16)));
extern const State D_007052A0;
s128 MonkeyGround_find(Name *, s128);
void *monkeyProcess_createHopWithJump(void *, s128, int, int);
s32 monkeyTask_update(void *, s32, u8, u8);
s32 monkeyProcess_update(void **, int);

static inline Vec offset(void)
{
    Words xy, zw;
    f32 x = -15.0f, z = 0.0f;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(z), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(z), "r"(x));
    return (Vec)__builtin_mips5900_ppacw(zw,xy);
}

/* Step after the appearance: the Santa monkey jumps to a point 15 units away in negative X and then behaves normally. */
int monkey_SantaProcess_jumpOut(Action10 *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        Name name;
        char *model = *(char **)(actor + 0x14);
        Vec start = *(Vec *)(model + 0x40);
        Vec end = __builtin_mips5900_vadd(15,start,offset(),start);
        s128 point = MonkeyGround_find(&name,(s128)end);
        void *task = monkeyProcess_createHopWithJump(actor,point,0,0);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_007052A0;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update((void **)p, arg);
    }
    return 0;
}
