#include "common.h"

/* Layout inferred from the state transitions, timers and two saved values. */
struct State {
    u8 pad[0x58];
    s32 current;
    u8 gap5C[4];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 disabled;
};

struct Object {
#ifndef VERSION_SCPS_15096
    u8 pad[0x10];
#endif
    State state;
    u8 gap8C[0x74];
    u128 pos;
#ifdef VERSION_SCPS_15096
    u8 gap110[0x1610];
#else
    u8 gap110[0x1630];
#endif
    u8 first[0x80], second[0x520], part[0x46C];
    u8 active, done;
    u8 gap214E[0x12];
    s32 saved, choice;
    u8 gap2168[0x18];
    s32 previous;
    f32 time, limit;
};

extern "C" {
extern u8 D_006B9460[], D_006B9470[], D_00698E48[];
void func_0010CD9C(void *);
void func_0010CD14(void *);
void func_001043E8(State *, s32, u8);
s32 func_00449280(Object *);
void func_00449118(Object *);
void func_0010A744(void *, s32);
void func_0010A73C(void *, s32);
s32 func_00108640(u128, f32);
s32 func_001058DC(const void *);
s32 func_0036F508(void *, s32, s32);
void func_0044809C(Object *);

void func_004476BC(Object *p)
{
    p->done = 0;
    p->active = 1;
    s32 step = -1;
    if (!p->state.disabled && !(p->state.timer > 0.0f))
        step = p->state.step;
    if (step == 0) {
        func_0010CD9C(p->first);
        func_0010CD14(p->second);
        if (p->time > p->limit) {
            func_001043E8(&p->state, 8, 1);
            return;
        }
        if (func_00449280(p)) {
            p->previous = p->state.current;
            func_001043E8(&p->state, 5, 1);
            return;
        }
        func_00449118(p);
        func_0010A744(p->part, 1);
        func_0010A73C(p->part, 0);
        /* matching device: keep the selected table in a0. */
        register const void *table asm("a0");
        if (func_00108640(p->pos, 0.5f))
            table = D_006B9470;
        else
            table = D_006B9460;
        State *state = &p->state;
        /* matching device: preserve a0 at the branch join. */
        asm("" : "+r"(table));
        s32 n = func_001058DC(table);
#ifndef VERSION_SCPS_15096
        /* matching device: keep the state pointer live and the barrier before the saved state load. */
        asm("" : "+r"(state) : : "memory");
#endif
        p->saved = p->state.current;
        p->choice = func_0036F508(D_00698E48, 1, 3);
        switch (n) {
        case 0: func_001043E8(state, 10, 1); break;
        case 1: func_001043E8(state, 12, 1); break;
        case 2: func_001043E8(state, 11, 1); break;
        case 3: p->state.timer = 1.0f; break;
        }
    }
    func_0044809C(p);
}
}
