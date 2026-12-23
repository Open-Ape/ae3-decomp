#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x1CC];
    u16 h1CC, h1CE;
    int pad;
    s32 sel;
} Self;

void *func_0038AA78(void *, s32);
void Octaword_fromText(Key *, const char *);
s32 func_00362178(Key *);
void func_0026CCF0(f32);
extern char D_00699D38[];
extern char D_006FD5D8[];
extern char D_006FD600[];
extern char D_006FD5E8[];

void func_002D8878(Self *self)
{
    char *pad = D_00699D38;
    Key key;
    if ((s32)func_0038AA78(pad, 0) == 4) {
        if (++self->sel >= 2)
            self->sel = 1;
        Octaword_fromText(&key, D_006FD5D8);
        func_00362178(&key);
    } else if ((s32)func_0038AA78(pad, 0) == 3) {
        s32 t = self->sel - 1;
        self->sel = t < 0 ? 0 : t;
        Octaword_fromText(&key, D_006FD5D8);
        func_00362178(&key);
    }

    s32 input = (s32)func_0038AA78(pad, 0);
    /* matching device: retain the selected mode in s2 across the second input query. */
    register s32 selected asm("s2") = 4;
    if (input == 6)
        goto select;
    if ((s32)func_0038AA78(pad, 0) == 5) {
        if (self->sel)
            goto select;
        self->h1CC = 3;
        func_0026CCF0(1.5f);
        Octaword_fromText(&key, D_006FD5E8);
        func_00362178(&key);
        self->h1CE = 18;
    }
    return;

select:
    self->sel = selected;
    self->h1CC = 2;
    Octaword_fromText(&key, D_006FD600);
    func_00362178(&key);
}
