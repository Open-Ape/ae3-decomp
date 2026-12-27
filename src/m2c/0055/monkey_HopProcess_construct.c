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

extern const State monkey_HopProcess_Step_Turn;
extern const State D_00704AE8;
extern const char monkey_HopProcess_vtable[], D_00704A20[];
extern s8 D_0072D4E0;
extern u8 D_0072D4E8[];
char *monkeyJump_find(void *);
void LetterFlags_construct(void *, const char *);
s32 LetterFlags_parse(void *, const void *);
void monkeyJump_destroyOptionLetters(void);
s32 atexit(void (*)(void));

/* Prepares a hop to a point: chooses the walking or running jump of the monkey if none is given, and skips the turn if
 * the jump options say so. */
void monkey_HopProcess_construct(Action *self, Actor *actor, s128 target, char *clip, _Bool flag, s32 option)
{
    StateCopy copy;
    State next;
    const char *keys;

    self->actor = actor;
    self->clip = clip;
    self->task = 0;
    self->unused14 = 0;
    self->alternate = flag;
    *(State *)&copy = monkey_HopProcess_Step_Turn;
    self->target = target;
    self->state = monkey_HopProcess_Step_Turn;
    self->vtable = monkey_HopProcess_vtable;
    /* matching device: store the option after the state. */
    asm("" : "+r"(option) : "m"(self->state));
    self->option = (void *)option;
    if (!clip) {
        char *high = actor->model + 0xE0;
        char *low = actor->model + 0xC0;
        self->clip = monkeyJump_find(!self->alternate ? low : high);
    }
    keys = self->clip + 0x40;
    if (!D_0072D4E0) {
        LetterFlags_construct(D_0072D4E8, D_00704A20);
        D_0072D4E0 = 1;
        atexit(monkeyJump_destroyOptionLetters);
    }
    if (LetterFlags_parse(D_0072D4E8, keys) & 1) {
        *(State *)&copy = D_00704AE8;
        self->state = D_00704AE8;
        *(State *)&next = D_00704AE8;
    }
}
