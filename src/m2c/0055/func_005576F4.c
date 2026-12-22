#include "common.h"

/* Provisional action layout. The EE compiler keeps the stack copies of the next state. */
typedef struct { u32 first; s32 second; } State;
/* matching device: the first stack copy has its own type, so its stores stay in retail order. */
typedef struct { s32 first; void *second; } StateCopy;
typedef struct { u8 pad0[0x10]; char *model; } Actor;
typedef struct {
    const void *vtable;
    Actor *actor;
    State state;
    void *task;
    void *unused14;
    u8 pad18[8];
    s128 target;
    char *clip;
    _Bool alternate;
    void *option;
} Action;

extern const State D_00704AE0;
extern const State D_00704AE8;
extern const char D_006B0BE0[], D_00704A20[];
extern s8 D_0072D4E0;
extern u8 D_0072D4E8[];
char *func_00317A3C(void *);
void func_00370718(void *, const char *);
s32 func_00370810(void *, const void *);
void func_0030C72C(void);
s32 atexit(void (*)(void));

void func_005576F4(Action *self, Actor *actor, s128 target, char *clip, _Bool flag, s32 option)
{
    StateCopy copy;
    State next;
    const char *keys;

    self->actor = actor;
    self->clip = clip;
    self->task = 0;
    self->unused14 = 0;
    self->alternate = flag;
    *(State *)&copy = D_00704AE0;
    self->target = target;
    self->state = D_00704AE0;
    self->vtable = D_006B0BE0;
    /* matching device: store the option after the state. */
    asm("" : "+r"(option) : "m"(self->state));
    self->option = (void *)option;
    if (!clip) {
        char *high = actor->model + 0xE0;
        char *low = actor->model + 0xC0;
        self->clip = func_00317A3C(!self->alternate ? low : high);
    }
    keys = self->clip + 0x40;
    if (!D_0072D4E0) {
        func_00370718(D_0072D4E8, D_00704A20);
        D_0072D4E0 = 1;
        atexit(func_0030C72C);
    }
    if (func_00370810(D_0072D4E8, keys) & 1) {
        *(State *)&copy = D_00704AE8;
        self->state = D_00704AE8;
        *(State *)&next = D_00704AE8;
    }
}
