#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
s32 MessagePipe_take();
extern M2C_UNK D_00716D00;
extern M2C_UNK D_00716D10;

void func_005C86B8(void *arg0) {
    u8 sp[0x20];
    u8 temp_t6;

    temp_t6 = M2C_FIELD(arg0, u8 *, 0x459);
    if (temp_t6 != 0) {
        if (temp_t6 == 1) {
            Octaword_fromText(sp, &D_00716D00);
            if (MessagePipe_take(arg0 + 0x45C, sp) != 0) {
                M2C_FIELD(arg0, u8 *, 0x459) = 0U;
            }
        }
    } else {
        Octaword_fromText(sp, &D_00716D10);
        if (MessagePipe_take(arg0 + 0x45C, sp) != 0) {
            M2C_FIELD(arg0, u8 *, 0x459) = 1U;
        }
    }
}
