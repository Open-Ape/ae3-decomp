#include "common.h"
#include "m2c_macros.h"

s32 func_0023C168(void *, const void *);
void Octaword_fromText(void *, const char *);

s32 func_0033A4D0(void **arg0, const char *key) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = M2C_FIELD(*arg0, s32 *, 0xFC);
    Octaword_fromText(sp, key);
    return func_0023C168((void *)temp_s0, sp);
}
