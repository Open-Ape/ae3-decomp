#include "common.h"
#include "m2c_macros.h"

s32 DIntr();
s32 sh_isValid();
s32 EIntr();
extern struct { s32 head[2]; s32 entries[512]; } D_0074FDC0;

/* Returns how many handles of the sound library are in use at the moment; no caller is known. */
s32 sh_countHandles(void) {
    s32 *var_s0;
    s32 temp_s3;
    s32 temp_v0;
    s32 var_s1;
    s32 var_s2;

    var_s1 = 0x1FF;
    var_s2 = 0;
    temp_s3 = DIntr();
    /* matching device: materialize the base separately from the entry offset. */
    s32 *base = D_0074FDC0.head;
    __asm__("" : "+r"(base));
    var_s0 = (s32 *)((u8 *)base + 8);
    do {
        var_s1 -= 1;
        temp_v0 = sh_isValid(*var_s0);
        var_s0++;
        if (temp_v0 != 0)
            var_s2++;
    } while (var_s1 >= 0);
    if (temp_s3 != 0) {
        EIntr();
    }
    return var_s2;
}
