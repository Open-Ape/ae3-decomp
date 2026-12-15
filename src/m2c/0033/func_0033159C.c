#include "common.h"
#include "m2c_macros.h"
void func_00323A38(void *, int);
void func_0033C35C(void *, s32);

s32 func_0033159C(void *arg0, s32 arg1) {
    s32 result;
    void *entry;

    result = 0;
    if (((u32)arg1 - 1) < 2U) {
        u8 *table = M2C_FIELD(arg0, u8 **, 0xC);
        u8 *address;
        /* matching device: keep the table base as the first add operand */
        asm("addu %0,%1,%2" : "=r"(address) : "r"(table), "r"(arg1 * 4));
        entry = *(void **)address;
        M2C_FIELD(entry, s8 *, 0x76) = 1;
        func_0033C35C(entry, 0);
        func_00323A38(arg0, 0);
        result = 1;
    }
    return result;
}
