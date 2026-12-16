#include "common.h"
#include "m2c_macros.h"
s32 func_001CBDB4();
int func_001CBDF8();
s32 func_00246F88();
int func_00350970();
M2C_UNK func_00350C18();
typedef struct { s128 a, b; } KeyCopy;
extern const KeyCopy D_00712750;
extern M2C_UNK D_00712770;
extern M2C_UNK D_00712778;

s32 func_0034AAC0(s32 arg0, s32 arg1) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x60] __attribute__((aligned(16)));
    s32 temp_v0;
    /* matching device: keep temp_v0_2 in v0 across its uses. */
    register s32 temp_v0_2 asm("v0");
    s32 var_s0;
    s32 var_t7;

    var_s0 = arg1;
    *(KeyCopy *)sp = D_00712750;
    func_00350C18((sp + 0x20), &D_00712770, func_00350970(), -1, var_s0);
    temp_v0 = func_00246F88(&D_00712778, func_001CBDF8());
    var_s0 = temp_v0;
    M2C_FIELD(sp, s128 *, 0x40) = M2C_FIELD(sp, s128 *, 0x20);
    M2C_FIELD(sp, s128 *, 0x50) = M2C_FIELD(sp, s128 *, 0x30);
    temp_v0_2 = func_001CBDB4(temp_v0, (sp + 0x40));
    __asm__("" : "+r"(temp_v0_2));
    var_t7 = temp_v0_2;
    if (temp_v0_2 == 0) {
        var_t7 = func_001CBDB4(var_s0, sp);
    }
    return var_t7;
}
