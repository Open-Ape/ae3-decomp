#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 pad0[0x198];
    u16 h198, h19A;
    s32 top;
    s32 cur;
    u8 pad1A4[8];
    s32 count;
} Self;

s32 func_0038AA78(void *, s32);
void Octaword_fromText(Key *, const char *);
void func_00362178(Key *);
void func_0026CCF0(f32);
extern char D_00699D38[];
extern char D_006F9BA8[];
extern char D_006F9BB8[];
extern char D_006F9BC8[];

void func_002C12F4(Self *self)
{
    char *pad = D_00699D38;
    Key key;
    if (func_0038AA78(pad, 2) == 2) {
        if (++self->cur == 6) {
            self->cur = 5;
            if (++self->top == 13)
                self->top = 12;
        }
        Octaword_fromText(&key, D_006F9BA8);
        func_00362178(&key);
    } else if (func_0038AA78(pad, 2) == 1) {
        if (--self->cur < 0) {
            s32 t;
            self->cur = 0;
            t = self->top - 1;
            self->top = t < 0 ? 0 : t;
        }
        Octaword_fromText(&key, D_006F9BA8);
        func_00362178(&key);
    }
    if (func_0038AA78(pad, 0) == 5) {
        s32 i = (self->cur + self->top) % 18;
        Octaword_fromText(&key, D_006F9BB8);
        func_00362178(&key);
        if (i == 0) {
            self->h19A = 7;
            self->h198++;
        } else if (i < self->count) {
            self->h19A = 4;
            func_0026CCF0(0.3f);
            self->h198++;
        }
    } else if (func_0038AA78(pad, 0) == 6) {
        self->h198++;
        self->h19A = 10;
        func_0026CCF0(0.3f);
        Octaword_fromText(&key, D_006F9BC8);
        func_00362178(&key);
    }
}
