#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006B36A0;
extern const s128 D_00710C10;
typedef struct { s32 a, b; } Pair;
extern const Pair D_00710C20;

void func_005AB658(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) D_00710C10;
    M2C_FIELD(arg0, _Bool *, 0x6D) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = arg1;
    M2C_FIELD(arg0, s128 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = D_00710C20.a;
    M2C_FIELD(arg0, s32 *, 0x30) = D_00710C20.b;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B36A0;
    M2C_FIELD(arg0, _Bool *, 0x28) = 0;
    M2C_FIELD(arg0, _Bool *, 0x29) = 0;
    M2C_FIELD(arg0, _Bool *, 0x2A) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    /* matching device: separate adjacent operations. */
    __asm__ volatile("" : : : "memory");
    M2C_FIELD(arg0, _Bool *, 0x6C) = 0;
}
