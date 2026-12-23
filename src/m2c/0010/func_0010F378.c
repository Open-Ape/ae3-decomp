#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);
M2C_UNK func_0023C194();
M2C_UNK Octaword_fromText();

s32 func_0010F378(void *arg0, const char *arg1) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), s32 *, 0xFC);
    Octaword_fromText(sp, arg1);
    return func_0023C194(temp_s0, sp, 0);
}
