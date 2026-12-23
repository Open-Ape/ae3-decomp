#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x1CC];
    u16 h1CC, h1CE;
    int pad;
    s32 sel;
} Self;

extern s32 D_00693A54;
void func_002C3EA8(void);
void *func_0038AA78(void *, s32);
void Octaword_fromText(Key *, const char *);
s32 func_00362178(Key *);
void func_0026CCF0(f32);
extern char D_00699D38[];
extern char D_006FD5D8[];
extern char D_006FD600[];
extern char D_006FD5E8[];

void func_002D871C(Self *self)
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
    if ((s32)func_0038AA78(pad, 0) == 6) {
        self->sel = 1;
        self->h1CC = 2;
        Octaword_fromText(&key, D_006FD600);
        func_00362178(&key);
    } else if ((s32)func_0038AA78(pad, 0) == 5) {
        self->h1CC = 3;
        func_0026CCF0(1.5f);
        self->h1CE = 17;
        Octaword_fromText(&key, D_006FD5E8);
        func_00362178(&key);
        D_00693A54 = self->sel;
        func_002C3EA8();
    }
}
