#include "common.h"
#include "m2c_macros.h"
s32 Octaword_fromText();
s32 func_003713F8();
typedef struct { s128 a, b; } Val32;
Val32 *func_003714A0(Val32 *, s32 *, void *);
extern s32 D_006ED2B8;
extern s32 D_006ED2C8;
extern s32 D_006ED2D8;
extern s32 D_006ED2E8;
extern s32 D_006ED300;
extern s32 D_006ED318;
extern s32 D_006ED338;
extern s32 D_006ED348;
extern s32 D_006ED358;
extern s32 D_006ED370;
extern s32 D_006ED388;
extern s32 D_006ED3A0;
extern s32 D_006ED3B0;

void func_00518128(void *arg0, s32 arg1) {
    u8 sp[0x40];

    Octaword_fromText(sp, &D_006ED2B8);
    M2C_FIELD(arg0, s8 *, 0x5C) = func_003713F8(arg1, sp);
    Octaword_fromText(sp, &D_006ED2C8);
    M2C_FIELD(arg0, s8 *, 0x5D) = func_003713F8(arg1, sp);
    Octaword_fromText(sp, &D_006ED2D8);
    M2C_FIELD(arg0, s8 *, 0x5E) = func_003713F8(arg1, sp);
    Octaword_fromText(sp, &D_006ED2E8);
    M2C_FIELD(arg0, s8 *, 0x5F) = func_003713F8(arg1, sp);
    Octaword_fromText(sp, &D_006ED300);
    M2C_FIELD(arg0, s8 *, 0x60) = func_003713F8(arg1, sp);
    Octaword_fromText(&(*(s128 *)(sp + 32)), &D_006ED318);
    func_003714A0((Val32 *)sp, (s32 *)arg1, &(*(s128 *)(sp + 32)));
    M2C_FIELD(arg0, s128 *, 0) = (*(s128 *)(sp + 0));
    M2C_FIELD(arg0, s128 *, 0x10) = (*(s128 *)(sp + 16));
    Octaword_fromText(&(*(s128 *)(sp + 32)), &D_006ED338);
    M2C_FIELD(arg0, s32 *, 0x54) = func_003713F8(arg1, &(*(s128 *)(sp + 32)));
    Octaword_fromText(&(*(s128 *)(sp + 32)), &D_006ED348);
    M2C_FIELD(arg0, s32 *, 0x58) = func_003713F8(arg1, &(*(s128 *)(sp + 32)));
    Octaword_fromText(sp, &D_006ED358);
    func_003714A0((Val32 *)(sp + 32), (s32 *)arg1, sp);
    M2C_FIELD(arg0, s128 *, 0x20) = (*(s128 *)(sp + 32));
    M2C_FIELD(arg0, s128 *, 0x30) = (*(s128 *)(sp + 48));
    Octaword_fromText(&(*(s128 *)(sp + 32)), &D_006ED370);
    M2C_FIELD(arg0, s8 *, 0x61) = func_003713F8(arg1, &(*(s128 *)(sp + 32)));
    Octaword_fromText(&(*(s128 *)(sp + 32)), &D_006ED388);
    M2C_FIELD(arg0, s8 *, 0x62) = func_003713F8(arg1, &(*(s128 *)(sp + 32)));
    Octaword_fromText(&(*(s128 *)(sp + 32)), &D_006ED3A0);
    func_003714A0((Val32 *)sp, (s32 *)arg1, &(*(s128 *)(sp + 32)));
    M2C_FIELD(arg0, s128 *, 0x40) = (*(s128 *)(sp + 0));
    Octaword_fromText(&(*(s128 *)(sp + 32)), &D_006ED3B0);
    M2C_FIELD(arg0, s32 *, 0x50) = func_003713F8(arg1, &(*(s128 *)(sp + 32)));
}
