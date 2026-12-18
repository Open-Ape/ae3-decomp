#include "common.h"

/* The name and state fields follow the sound copy and initialization flag. */
typedef struct { s128 a, b; } Name;
typedef struct { s32 callback; u8 initialized; } State;
extern State D_00647B98;
extern s32 D_0073B594;
extern s32 D_006496FC;
extern f32 D_00635484;
extern char D_00699D38[];
extern Name D_006E3FE0;
void func_0021F9F4(f32);
void *func_0038AA78(void *, s32);
s32 func_00362178(Name *);
void func_0038BE60(void *, s32);
void func_0021FD7C(void);

void func_002201C8(void)
{
    Name sound;
    State *state = &D_00647B98;
    /* matching device: combine the input and timeout flags in t7. */
    register s32 pressed asm("t7");

    if (!state->initialized) {
        D_0073B594 = 0;
        state->initialized = 1;
    }
    func_0021F9F4(0.0f);
    char *pad = D_00699D38;
    /* matching device: hold the first button test in s1 through the next poll. */
    register s32 first asm("s1") = (s32)func_0038AA78(pad, 0);
    first ^= 9;
    first = first == 0;
    first |= (s32)func_0038AA78(pad, 0) == 5;
    pressed = D_00635484 * 8.0f <= (f32)D_0073B594++;
    pressed = first | pressed;
    if (pressed) {
        if (D_006496FC & 2) {
            sound = D_006E3FE0;
            func_00362178(&sound);
        }
        func_0038BE60(state, (s32)func_0021FD7C);
    }
}
