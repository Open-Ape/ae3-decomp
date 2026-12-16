#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdaPv();
s128 *_Znaj();
void func_004FDFC4();

void func_00240F30(void *arg0, void *arg1, s128 *arg2, s32 *arg3, s32 arg4) {
    s128 *temp_a0;
    s128 *temp_v0;
    s128 *var_a2;
    s128 *var_s0;
    s32 *var_a3;
    s32 temp_t5;
    s32 var_s1;
    s32 var_t4;
    void *temp_t6;
    void *var_a1;

    if (M2C_FIELD(arg0, s32 *, 4) != arg4) {
        temp_a0 = M2C_FIELD(arg0, s128 **, 0);
        if (temp_a0 != NULL) {
            _ZdaPv(temp_a0);
        }
        M2C_FIELD(arg0, s32 *, 4) = arg4;
        var_s1 = arg4 - 1;
        temp_v0 = _Znaj(arg4 * 0x50);
        if (arg4 != 0) {
            var_s0 = temp_v0;
            do {
                var_s1 -= 1;
                func_004FDFC4(var_s0);
                var_s0 += 5;
            } while (var_s1 != -1);
        }
        M2C_FIELD(arg0, s128 **, 0) = temp_v0;
    }
    if (M2C_FIELD(arg0, s32 *, 4) > 0) {
        s128 *rows = M2C_FIELD(arg0, s128 **, 0);
        var_t4 = 0;
        /* matching device: initialize the loop counter before the row pointers */
        __asm__ volatile("" : "+r"(var_t4) : "r"(rows));
        var_a3 = arg3;
        var_a2 = arg2;
        var_a1 = arg1;
        do {
            temp_t5 = *var_a3;
            var_a3++;
            temp_t6 = (void *)((var_t4 * 0x50) + (s32)rows);
            var_t4 += 1;
            M2C_FIELD(temp_t6, s128 *, 0) = (s128) M2C_FIELD(var_a1, s128 *, 0);
            M2C_FIELD(temp_t6, s32 *, 0x40) = temp_t5;
            M2C_FIELD(temp_t6, s128 *, 0x10) = (s128) M2C_FIELD(var_a1, s128 *, 0x10);
            M2C_FIELD(temp_t6, s128 *, 0x20) = (s128) M2C_FIELD(var_a1, s128 *, 0x20);
            var_a1 += 0x30;
            M2C_FIELD(temp_t6, s128 *, 0x30) = (s128) *var_a2;
            var_a2++;
        } while (var_t4 < M2C_FIELD(arg0, s32 *, 4));
    }
}
