#include "common.h"
#include "m2c_macros.h"

void func_0032143C(void *, s32);
extern M2C_UNK D_006B1CD8;
extern M2C_UNK D_006B1CF8;
extern s128 D_00709DB0;
typedef struct { s32 a, b; } StatePair;
extern const StatePair D_00709DC0;

void func_0058112C(void *arg0, void *arg1)
{
    M2C_FIELD(arg0, void **, 0x20) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) D_00709DB0;
    M2C_FIELD(arg0, s32 *, 0x2C) = D_00709DC0.a;
    M2C_FIELD(arg0, s32 *, 0x30) = D_00709DC0.b;

    M2C_FIELD(arg0, s16 *, 0x76) = -1;
    M2C_FIELD(arg0, s16 *, 0x78) = -1;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1CD8;
    M2C_FIELD(arg0, s16 *, 0x7A) = -1;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s16 *, 0x7C) = -1;
    M2C_FIELD(arg0, _Bool *, 0x28) = 0;
    M2C_FIELD(arg0, _Bool *, 0x29) = 0;
    M2C_FIELD(arg0, _Bool *, 0x2A) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, _Bool *, 0x70) = 0;
    M2C_FIELD(arg0, _Bool *, 0x71) = 0;
    M2C_FIELD(arg0, _Bool *, 0x72) = 0;
    M2C_FIELD(arg0, _Bool *, 0x73) = 0;
    func_0032143C(arg0 + 0x80, 0x12C);
    M2C_FIELD(arg0, void **, 0x8C) = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x80) = &D_006B1CF8;
}
