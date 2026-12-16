/* matching device: -fno-gcse preserves the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"
extern M2C_UNK D_006A7730;

struct B_0017CC68 {
    u8 data[0x58];
    B_0017CC68();
};

B_0017CC68::B_0017CC68() {
    void *arg0 = this;
    /* matching device: pin var_t4 for the two-element loop. */
    register s32 var_t4 asm("t4");
    /* matching device: pin temp_t5 for the two-element loop. */
    register u8 *temp_t5 asm("t5");

    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A7730;
    var_t4 = 0;
    M2C_FIELD(arg0, s8 *, 0x54) = 0;
    M2C_FIELD(arg0, s8 *, 0x56) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = -1;
    do {
        /* matching device: materialize the null handle in the loop. */
        register s32 empty asm("t7") = -1;
        temp_t5 = (u8 *)arg0;
        temp_t5 += var_t4 * 8;
        /* matching device: constrain the lifetime of empty. */
        __asm__("" : "+r"(empty));
        var_t4 += 1;
        s32 handle = empty;
        M2C_FIELD(temp_t5, s32 *, 0x30) = handle;
        M2C_FIELD(temp_t5, s32 *, 0x2C) = 0;
    } while (var_t4 < 2);
}
