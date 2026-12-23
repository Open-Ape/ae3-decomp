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

void func_002CAF94(Self *self)
{
    char *pad = D_00699D38;
    Key key;
    if (func_0038AA78(pad, 2) == 2) {
        if (++self->sel == 4)
            self->sel = 0;
        Octaword_fromText(&key, D_006FB9F0);
        func_00362178(&key);
    } else if (func_0038AA78(pad, 2) == 1) {
        if (--self->sel < 0)
            self->sel = 3;
        Octaword_fromText(&key, D_006FB9F0);
        func_00362178(&key);
    }
    if (func_0038AA78(pad, 0) == 5) {
        switch (self->sel) {
        case 0:
            self->h18E = 12;
            self->h18C++;
            Octaword_fromText(&key, D_006FBA00);
            func_00362178(&key);
            break;
        case 1:
            self->h18E = 9;
            func_0026CCF0(0.3f);
            self->h18C++;
            Octaword_fromText(&key, D_006FBA10);
            func_00362178(&key);
            break;
        case 2:
            self->h18E = 3;
            func_0026CCF0(0.3f);
            self->h18C++;
            Octaword_fromText(&key, D_006FBA10);
            func_00362178(&key);
            break;
        case 3:
            self->sel = 1;
            self->h18C = 6;
            Octaword_fromText(&key, D_006FBA10);
            func_00362178(&key);
            break;
        }
    } else if (func_0038AA78(pad, 0) == 6) {
        self->h18E = 12;
        self->h18C++;
        Octaword_fromText(&key, D_006FBA00);
        func_00362178(&key);
    } else if (func_0038AA78(pad, 0) == 9) {
        self->h18E = 12;
        self->h18C++;
        Octaword_fromText(&key, D_006FBA00);
        func_00362178(&key);
    }
}
