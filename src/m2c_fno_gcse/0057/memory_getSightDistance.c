/* matching device: -fno-gcse preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

extern u8 D_00696D04;

/* matching device: packed pmaxw */
static inline s32 EE_pmaxw(s32 a, s32 b) { s32 r; __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s32 a) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
f32 memory_getSightDistance(void *arg0, s32 arg1) {
    f32 var_f1;
    s32 var_a1;
    void *temp_t5;

    var_a1 = arg1;
    if (D_00696D04 != 0) {
        if (var_a1 >= 3) {
            var_a1 = EE_wordx(EE_pmaxw(8, var_a1));
        }
    }
    temp_t5 = M2C_FIELD(arg0, void **, 0);
    var_f1 = M2C_FIELD(temp_t5, f32 *, 0x390);
    switch (var_a1) {
    case 0:
        var_f1 = M2C_FIELD(temp_t5, f32 *, 0x384);
        break;
    case 1:
        var_f1 = M2C_FIELD(temp_t5, f32 *, 0x388);
        break;
    case 2:
        var_f1 = M2C_FIELD(temp_t5, f32 *, 0x38C);
        break;
    case 3:
        var_f1 = M2C_FIELD(temp_t5, f32 *, 0x390);
        break;
    case 4:
        var_f1 = M2C_FIELD(temp_t5, f32 *, 0x394);
        break;
    case 5:
        var_f1 = M2C_FIELD(temp_t5, f32 *, 0x398);
        break;
    case 6:
        var_f1 = M2C_FIELD(temp_t5, f32 *, 0x39C);
        break;
    case 7:
        var_f1 = M2C_FIELD(temp_t5, f32 *, 0x3A0);
        break;
    case 8:
        var_f1 = M2C_FIELD(temp_t5, f32 *, 0x3A4);
        break;
    case 9:
        var_f1 = M2C_FIELD(temp_t5, f32 *, 0x3A8);
        break;
    }
    return var_f1 * M2C_FIELD(arg0, f32 *, 4);
}
