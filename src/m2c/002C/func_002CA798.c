#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x18C];
    u16 h18C, h18E;
    s32 sel;
} Self;

s32 func_0038AA78(void *, s32);
void Octaword_fromText(Key *, const char *);
void func_00362178(Key *);
void func_0026CCF0(f32);
extern char D_00699D38[];
extern char D_006FB9F0[];
extern char D_006FBA00[];
extern char D_006FBA10[];

void func_002CA798(Self *self)
{
    char *pad = D_00699D38;
    Key key;
    if (func_0038AA78(pad, 0) == 4) {
        if (++self->sel >= 2)
            self->sel = 1;
        Octaword_fromText(&key, D_006FB9F0);
        func_00362178(&key);
    } else if (func_0038AA78(pad, 0) == 3) {
        s32 t = self->sel - 1;
        self->sel = t < 0 ? 0 : t;
        Octaword_fromText(&key, D_006FB9F0);
        func_00362178(&key);
    }
    if (func_0038AA78(pad, 0) == 5) {
        if (self->sel == 1) {
            self->h18E = 1;
            self->h18C++;
            self->sel = 3;
            Octaword_fromText(&key, D_006FBA00);
            func_00362178(&key);
        } else if (self->sel == 0) {
            self->h18C = 2;
            self->h18E = 13;
            func_0026CCF0(1.5f);
            Octaword_fromText(&key, D_006FBA10);
            func_00362178(&key);
        }
    } else if (func_0038AA78(pad, 0) == 6) {
        self->h18E = 1;
        self->h18C++;
        self->sel = 3;
    } else if (func_0038AA78(pad, 0) == 9) {
        self->h18E = 12;
        self->h18C = 2;
        Octaword_fromText(&key, D_006FBA00);
        func_00362178(&key);
    }
}
