#include "common.h"
#include "m2c_macros.h"

void func_0032143C(void *, s32);
extern M2C_UNK D_006B2E88;
extern M2C_UNK D_006B2EA8;
extern const s128 D_0070E8D0;
typedef struct { s32 a, b; } Pair;
extern const Pair D_0070E8E0;

void func_0059AE60(void *arg0, s32 arg1) {
    s32 var_t3;
    void *var_t4;

    M2C_FIELD(arg0, s32 *, 0x20) = arg1;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    var_t4 = arg0 + 0x50;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) D_0070E8D0;
    var_t3 = 2;
    M2C_FIELD(arg0, Pair *, 0x2C) = D_0070E8E0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2E88;
    M2C_FIELD(arg0, _Bool *, 0x28) = 0;
    M2C_FIELD(arg0, _Bool *, 0x29) = 0;
    M2C_FIELD(arg0, _Bool *, 0x2A) = 0;
    do {
        M2C_FIELD(var_t4, s32 *, 0x10) = 0;
        M2C_FIELD(var_t4, s128 *, 0) = (s128) 0;
        var_t3 -= 1;
        var_t4 += 0x20;
    } while (var_t3 != -1);
    M2C_FIELD(arg0, s32 *, 0xB0) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4) = 0;
    M2C_FIELD(arg0, s32 *, 0xB8) = 0;
    func_0032143C(arg0 + 0xBC, 0x65);
    M2C_FIELD(arg0, void **, 0xC8) = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0xBC) = &D_006B2EA8;
}
