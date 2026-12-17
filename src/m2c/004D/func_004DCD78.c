#include "common.h"

void func_004DCD78(s32 *arg0) {
    s32 *var_t7;
    s32 temp_t7;
    s32 var_t1;

    /* matching device: keep the second loop base index in t2. */
    register s32 var_t2 asm("t2");
    s32 var_t4;
    s32 var_t5;
    s32 var_t5_2;
    s32 var_t6;
    s32 var_t6_2;
    u32 temp_t3;

    var_t6 = 4;
    var_t7 = arg0;
    do {
        *var_t7 = 0;
        var_t6 -= 1;
        var_t7++;
    } while (var_t6 >= 0);
    var_t1 = 0;
    var_t2 = 0;

    /* matching device: initialize the base index before entering the loop. */
    __asm__ volatile("" : : "r"(var_t2));
    do {
        var_t4 = 0;
        var_t5 = var_t2 * 4;
        temp_t3 = (u32)(arg0 + 1);
loop_4:
        var_t4 += 1;

        /* matching device: keep the column update ahead of address calculation. */
        __asm__ volatile("");
        *(s32 *)(var_t5 + temp_t3 + 0x10) = 0;
        var_t5 += 4;
        if (var_t4 < 3) {
            goto loop_4;
        }
        var_t1 += 1;
        var_t2 += 3;
    } while (var_t1 < 4);
    s32 row;
    var_t6_2 = 0;
    do {
        row = var_t6_2;
        /* matching device: separate the current and next row registers. */
        __asm__("" : "+r"(row));
        var_t5_2 = 0;
loop_8:
        temp_t7 = ((row * 6) + var_t5_2) * 4;
        var_t5_2 += 1;
        *(s32 *)(temp_t7 + temp_t3 + 0x40) = 0;
        if (var_t5_2 < 6) {
            goto loop_8;
        }
        var_t6_2 = row + 1;
    } while (var_t6_2 < 5);
}
