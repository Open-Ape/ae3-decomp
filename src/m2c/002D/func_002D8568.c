#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x150];
    u8 sub[0x78];
    s32 h1C8;
    u16 h1CC, h1CE;
    u8 pad1D0[4];
    s32 sel;
} Self;

s32 func_0038AA78(void *, s32);
void Octaword_fromText(Key *, const char *);
void func_00362178(Key *);
void func_0026CCF0(f32);
void func_002D8360(s32, void *);
extern char D_00699D38[];
extern char D_006FD5D8[];
extern char D_006FD5E8[];

void func_002D8568(Self *self)
{
    char *pad = D_00699D38;
    Key key;
    if (func_0038AA78(pad, 2) == 2) {
        if (++self->sel == 5)
            self->sel = 0;
        Octaword_fromText(&key, D_006FD5D8);
        func_00362178(&key);
    } else if (func_0038AA78(pad, 2) == 1) {
        if (--self->sel < 0)
            self->sel = 4;
        Octaword_fromText(&key, D_006FD5D8);
        func_00362178(&key);
    }
    if (func_0038AA78(pad, 0) == 5 || func_0038AA78(pad, 0) == 9) {
        Octaword_fromText(&key, D_006FD5E8);
        func_00362178(&key);
        if (self->sel == 0) {
            self->h1CC = 3;
            func_0026CCF0(1.5f);
            self->h1CE = 17;
        } else if (self->sel == 1) {
            self->h1CE = 6;
            self->h1CC++;
            func_0026CCF0(0.3f);
        } else if (self->sel == 2) {
            self->h1CE = 9;
            self->h1CC++;
            func_0026CCF0(0.3f);
        } else if (self->sel == 3) {
            self->h1CE = 12;
            self->h1CC++;
            func_0026CCF0(0.3f);
        } else if (self->sel == 4) {
            func_002D8360(self->h1C8, self->sub);
            self->sel = 1;
            self->h1CC = 15;
        }
    }
}
