#include "common.h"

typedef struct {
    s32 field_00[7];
    s32 birth_a[7];   /* 0x1C */
    s32 birth_b[7];   /* 0x38 */
    s32 sex_a;        /* 0x54 */
    s32 sex_b;        /* 0x58 */
    s32 score;        /* 0x5C */
    s32 affinity;     /* 0x60 */
    f32 rhythm;       /* 0x64 */
    s32 advice_kind;  /* 0x68 */
    s32 advice_a;     /* 0x6C */
    s32 advice_b;     /* 0x70 */
} MatchReading;

extern s32 D_00646A70[11][11];
extern f32 D_00646938[];
extern f32 D_006469A0[];

s32 func_001F6F14(void *, s32 *);
f32 func_001F7074(void *, s32, f32);
f32 func_001F713C(void *, s32, f32);
f32 func_001F7204(void *, s32, f32);
f32 func_001F72A0(void *, f32 *, s32, s32);

/* matching device: the retail schedule shows abs.s issued as an opaque instruction, not as the fabsf built-in. */
static inline f32 AbsF(f32 x)
{
    f32 r;
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

void func_001F74D0(MatchReading *self)
{
    s32 a, b, i;
    f32 sum, wave_a, wave_b;

    a = func_001F6F14(self, self->birth_a);
    if (a == 11)
        a = 9;
    if (a == 22)
        a = 10;
    b = func_001F6F14(self, self->birth_b);
    if (b == 11)
        b = 9;
    if (b == 22)
        b = 10;

    if (self->sex_a == 0 && self->sex_b == 1)
        self->affinity = D_00646A70[b][a];
    else if (self->sex_a == 1 && self->sex_b == 0)
        self->affinity = D_00646A70[a][b];
    else
        self->affinity = 9 - D_00646A70[a][b];

    sum = func_001F72A0(self, D_00646938, 0, 0);
    sum += func_001F72A0(self, D_00646938, 0, 1);
    sum += func_001F72A0(self, D_00646938, 0, 2);
    sum += func_001F72A0(self, D_00646938, 1, 0);
    sum += func_001F72A0(self, D_00646938, 1, 1);
    sum += func_001F72A0(self, D_00646938, 1, 2);
    sum *= 0.16666666f;

    wave_a = func_001F7074(self, 0, 0.0f);
    wave_a += func_001F7204(self, 0, 0.0f);
    wave_a += func_001F713C(self, 0, 0.0f);
    wave_a *= 0.3333333f;
    wave_b = func_001F7074(self, 1, 0.0f);
    wave_b += func_001F7204(self, 1, 0.0f);
    wave_b += func_001F713C(self, 1, 0.0f);
    wave_b *= 0.3333333f;

    sum += 1.0f - AbsF(wave_a - wave_b);
    self->rhythm = sum * 7.8f;
    self->score = self->affinity * 10 + (s32)self->rhythm;
    if (self->score > 100)
        self->score = 100;
    if (self->score < 0)
        self->score = 0;

    self->advice_kind = -1;
    for (i = 0; i < 3; i++) {
        if (func_001F72A0(self, D_006469A0, 1, i) == 7.0f) {
            self->advice_kind = i;
            break;
        }
    }
    if (self->advice_kind == -1) {
        if (AbsF(func_001F7074(self, 1, 0.5f)) >= AbsF(func_001F713C(self, 1, 0.5f))) {
            if (AbsF(func_001F7074(self, 1, 0.5f)) >= AbsF(func_001F7204(self, 1, 0.5f)))
                self->advice_kind = 0;
            else
                self->advice_kind = 2;
        } else {
            if (AbsF(func_001F713C(self, 1, 0.0f)) >= AbsF(func_001F7204(self, 1, 0.0f)))
                self->advice_kind = 1;
            else
                self->advice_kind = 2;
        }
    }
    self->advice_a = (s32)func_001F72A0(self, D_006469A0, 0, self->advice_kind);
    self->advice_b = (s32)func_001F72A0(self, D_006469A0, 1, self->advice_kind);
}
