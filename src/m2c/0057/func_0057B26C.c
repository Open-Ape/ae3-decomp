#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    u8 f10[0xC];
    u8 f1C[0x18];
    u8 f34;
    u8 pad35[0x5B];
    u8 f90;
} Obj;

extern const State D_007088C0;
s32 func_00314B14(void *);
int func_0057B2F4(State *, Obj *, void *, s32);

int func_0057B26C(Obj *p, s32 arg)
{
    int result;

    if (!p->f90) {
        u8 ok = func_00314B14(p->f1C);
        if (ok) {
            State copy, next;
            next = D_007088C0;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        }
    }
    result = func_0057B2F4(&p->state, p, p->f10, arg);
    p->f34 = 0;
    return result;
}
