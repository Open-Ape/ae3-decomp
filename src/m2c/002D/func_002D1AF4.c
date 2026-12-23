#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x560];
    s32 sel;
    u16 state, next;
    s32 mode, flags;
} Self;

void *func_0038AA78(void *, s32);
void Octaword_fromText(Key *, const char *);
s32 func_00362178(Key *);
void func_0026CCF0(f32);
extern char D_00699D38[];
extern char D_006FCA10[];
extern char D_006FCA20[];
extern char D_006FC8E8[];

void func_002D1AF4(Self *self)
{
    char *pad = D_00699D38;
    Key key;
    if ((s32)func_0038AA78(pad, 2) == 2) {
        if (++self->sel == 5)
            self->sel = 4;
        Octaword_fromText(&key, D_006FCA10);
        func_00362178(&key);
    } else if ((s32)func_0038AA78(pad, 2) == 1) {
        s32 t = self->sel - 1;
        self->sel = t < 0 ? 0 : t;
        Octaword_fromText(&key, D_006FCA10);
        func_00362178(&key);
    }
    if ((s32)func_0038AA78(pad, 0) == 5) {
        Octaword_fromText(&key, D_006FC8E8);
        func_00362178(&key);
        self->flags |= 2;
    } else if ((s32)func_0038AA78(pad, 0) == 6) {
        Octaword_fromText(&key, D_006FCA20);
        func_00362178(&key);
        if (self->mode == 2) {
            self->flags |= 0x402;
        } else {
            self->next = 5;
            self->state++;
            func_0026CCF0(0.3f);
        }
    }
}
