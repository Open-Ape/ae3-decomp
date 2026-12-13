#include "common.h"
#include "m2c_macros.h"
void func_004B4DD0(s128 *);

void func_004A9280(void *arg0)
{
    void *var_s0;
    s32 var_s2;
    s32 var_t6;

    var_s0 = arg0 + 0x50;
    var_s2 = 2;
    func_004B4DD0(arg0 + 0x10);
    do {
        var_s2 -= 1;
        func_004B4DD0(var_s0);
        var_s0 += 0x40;
    } while (var_s2 != -1);
    var_t6 = 2;
    do {
        var_t6--;
    } while (var_t6 != -1);
    M2C_FIELD(arg0, s32 *, 0x140) = 0;
}
