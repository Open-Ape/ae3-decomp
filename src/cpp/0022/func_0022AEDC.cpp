#include "common.h"

/* Partial layouts inferred from the shared counter and flag updates. */
struct CounterState { u8 pad[4]; bool started; };
struct Part { u32 field0, flags; };
struct Pair { Part *first, *second; };

extern "C" {
extern CounterState D_00647C40;
extern Pair *D_00647C60;
extern void *D_0073B658, *D_0073B770;
extern s32 D_0073B774;
void func_004ED768(Pair *);
void func_00275C90(void *);
void func_002299E8();
void func_0038BE60(CounterState *, void (*)());
void func_00362DA4(void *, f32);
}

extern "C" void func_0022AEDC()
{
    CounterState *state = &D_00647C40;
    if (!state->started) {
        D_0073B774 = 0;
        state->started = true;
    }
    Pair *pair = D_00647C60;
    pair->first->flags |= 12;
    pair->second->flags |= 12;
    func_004ED768(pair);
    if (D_0073B774++ >= 60) {
        void *old = D_0073B770;
        if (old) {
            func_00275C90(old);
            ::operator delete(old);
        }
        func_0038BE60(state, func_002299E8);
    } else {
        /* matching device: keep the lower bound in the outgoing float register. */
        register f32 zero asm("$f12") = 0;
        func_00362DA4(D_0073B658, zero >? (1.0f - D_0073B774 * (1.0f / 59.0f)));
    }
}
