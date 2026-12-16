#include "common.h"
#include "m2c_macros.h"
void func_0025B550();
void func_0028E6A4();
void *func_005563B0();
extern M2C_UNK D_006B0AB0;
/* matching device: the two-word key is loaded without assuming doubleword alignment. */
extern struct __attribute__((packed)) { s64 value; } D_00703E90;
extern M2C_UNK D_00703E98;

void func_00305768(M2C_UNK **arg0) {
    s32 *var_t5;
    s32 *var_t6;
    s32 var_a7;
    s32 var_t4;

    func_0025B550(arg0);
    *arg0 = &D_006B0AB0;
    func_0028E6A4((u8 *)arg0 + 0x238);
    var_t5 = (s32 *)((u8 *)arg0 + 0x760);
    var_a7 = 4;
    do {
        var_t6 = var_t5;
        var_t4 = 1;
loop_2:
        *var_t6 = 0;
        var_t4 -= 1;
        var_t6++;
        if (var_t4 != -1) {
            goto loop_2;
        }
        var_a7 -= 1;
        var_t5 += 2;
    } while (var_a7 != var_t4);
    func_005563B0(arg0, &D_00703E98, D_00703E90.value, 0x10);
}
