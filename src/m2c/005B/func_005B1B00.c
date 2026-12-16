#include "common.h"
#include "m2c_macros.h"
void func_0032143C(void *, s32);
extern M2C_UNK D_006B3C98;
extern M2C_UNK D_006B3CB8;
extern s128 D_00713470;
typedef struct { s32 a, b; } StatePair;
extern const StatePair D_00713480;

void func_005B1B00(void *arg0, s32 arg1, s32 arg2) {
    /* matching device: pin var_t6 to its original register. */
    register s32 var_t6 asm("t6");

    M2C_FIELD(arg0, s32 *, 0x20) = arg1;
    M2C_FIELD(arg0, s32 *, 0x38) = arg2;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) D_00713470;
    M2C_FIELD(arg0, StatePair *, 0x2C) = D_00713480;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3C98;
    /* matching device: order the adjacent field stores. */
    __asm__ volatile("" : : "m"(M2C_FIELD(arg0, M2C_UNK **, 0)) : "memory");
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, _Bool *, 0x28) = 0;
    M2C_FIELD(arg0, _Bool *, 0x29) = 0;
    M2C_FIELD(arg0, _Bool *, 0x2A) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    var_t6 = 3;
    /* matching device: keep var_t6 live here. */
    __asm__ volatile("" : : "r"(var_t6));
    /* matching device: keep the 0x24 clear outside the countdown. */
    __asm__ volatile("" : : "r"(var_t6));
    do {
        var_t6 -= 1;
    } while (var_t6 != -1);
    func_0032143C(arg0 + 0xC0, 0x64);
    M2C_FIELD(arg0, void **, 0xCC) = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0xC0) = &D_006B3CB8;
}
