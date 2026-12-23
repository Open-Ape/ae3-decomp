#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, const char *);
M2C_UNK func_0050C934();

s32 func_0025645C(s32 *arg0, const char *name) {
    u8 sp[0x20];
    Octaword_fromText(sp, name);
    return func_0050C934(*arg0, sp);
}
