#include "common.h"
#include "m2c_macros.h"

s32 func_0025C8D0();
s32 func_0025C9E0(void *, u8);
s32 func_00290EC4(s32);
s32 func_0029105C();
typedef struct { s128 lo, hi; } Name;
Name Octaword_fromText(const char *);
extern s32 D_00691FD8;
extern M2C_UNK D_006E8C20;
extern M2C_UNK D_006E8C28;

s32 func_00236570(void) {
    Name name;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_t6;
    s32 var_s2;

    name = Octaword_fromText((const char *)&D_006E8C20);
    {
        /* matching device: stage the value in v0 before assignment. */
        register __typeof__(var_s2) stage asm("v0") = func_00290EC4((s32)&name);
        /* matching device: make the register binding visible to the compiler. */
        __asm__("" : "+r"(stage));
        var_s2 = stage;
    }
    name = Octaword_fromText((const char *)&D_006E8C28);
    temp_s3 = func_00290EC4((s32)&name);
loop_1:
    if (temp_s3 >= var_s2) {
        temp_t6 = var_s2 << 6;
        var_s2 += 1;
        temp_s1 = D_00691FD8 + temp_t6;
        if (func_0029105C(temp_s1) == 0) {
            /* matching device: set the skip argument before the branch. */
            register s32 zero asm("a1") = 0;

            temp_s0 = func_0025C9E0((void *)temp_s1, zero);

            if (temp_s0 != func_0025C8D0(temp_s1, 0)) {
                goto loop_1;
            }
            return 1;
        } else {
            goto loop_1;
        }
    }
    return 0;
}
