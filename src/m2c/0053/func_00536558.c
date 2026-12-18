#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0038D2DC(void *, s32);
void func_0038D610(void *, s32);
void func_0038DA5C(void *, s32);
s32 func_0038E4BC(void **, const char *);
s32 func_0038FCC4(void *, const char *, const char *, const char *);
int sprintf(char *, const char *, ...);
extern void *D_006A3320;
extern const char D_006F2F28[], D_006F2F30[], D_006F3018[];
extern const char D_006F3020[], D_006F3030[], D_006F3040[], D_006F3050[];

void func_00536558(void ***self)
{
    char name[32];
    *self = 0;
    void **model = _Znwj(0x1C);
    model[0] = 0;
    model[2] = 0;
    model[1] = 0;
    model[3] = 0;
    model[4] = 0;
    model[5] = 0;
    *self = model;
    if (!D_006A3320)
        D_006A3320 = _Znwj(1);
    s32 i = 0;
    func_0038D2DC(model, func_0038FCC4(D_006A3320, D_006F3018, D_006F2F28, D_006F2F30));
    func_0038D610(model, 8);
    func_0038DA5C(*self, 4);
    do {
        sprintf(name, D_006F3020, i);
        u32 base = (u32)self + 4;
        u32 shift = i * 4;

        u8 *slot = (u8 *)(shift + base);
        M2C_FIELD(slot, s32 *, 0) = func_0038E4BC(*self, name);
        sprintf(name, D_006F3030, i);
        M2C_FIELD(slot, s32 *, 0x14) = func_0038E4BC(*self, name);
        sprintf(name, D_006F3040, i);
        M2C_FIELD(slot, s32 *, 0x28) = func_0038E4BC(*self, name);
        sprintf(name, D_006F3050, i);
        M2C_FIELD(slot, s32 *, 0x3C) = func_0038E4BC(*self, name);
        M2C_FIELD((u8 *)((u32)i + (u32)self), _Bool *, 0x7C) = 0;
        ++i;
        M2C_FIELD(slot, s32 *, 0x50) = 0;
    } while (i < 5);
}
