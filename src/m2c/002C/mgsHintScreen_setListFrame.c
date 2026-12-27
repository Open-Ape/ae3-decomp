#include "common.h"

typedef struct { s32 a, b, c, d; } D7EB4_s;

/* Sets all pictures of the list of hints to the given frame of their animation. */
void mgsHintScreen_setListFrame(s32 arg0, D7EB4_s *arg1, s32 arg2) {
    s32 *var_a1;
    register s32 *base asm("$13"); /* matching device: register pin */
    register s32 i asm("$14"); /* matching device: register pin */
    s32 j;

    i = 0;
loop_1:
    base = &arg1->c;

    base[i << 2] = arg2;
    i++;

    if (i < 2) {
        goto loop_1;
    }
    var_a1 = (s32 *)((u8 *)arg1 + 0x28);
    j = 5;
loop_3:
    *var_a1 = arg2;
    j--;
    var_a1 += 4;
    if (j >= 0) {
        goto loop_3;
    }
    __asm__("" : "+r"(base), "+r"(i)); /* matching device: asm use keeps both pins */
    base[0x20] = arg2;
    base[0x24] = arg2;
}
