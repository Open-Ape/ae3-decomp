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
s32 TriggerWatch_isOn(void *);
int monkey_ShovelProcess_updateStep(State *, Obj *, void *, s32);

/* Runs the current step each frame; once the trigger of the escape path is on, it switches to the jump toward that
 * path. Also forgets the hit of this frame. */
int monkey_ShovelProcess_update(Obj *p, s32 arg)
{
    int result;

    if (!p->f90) {
        u8 ok = TriggerWatch_isOn(p->f1C);
        if (ok) {
            State copy, next;
            next = D_007088C0;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        }
    }
    result = monkey_ShovelProcess_updateStep(&p->state, p, p->f10, arg);
    p->f34 = 0;
    return result;
}
