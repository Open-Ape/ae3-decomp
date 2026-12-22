#include "common.h"
#include "m2c_macros.h"

void (**func_00498AB8(M2C_UNK))();                  /* extern */
typedef struct { s32 a; u8 pad[0x2C]; } S1531D4;
extern S1531D4 D_00633C18[];

s32 func_001531D4(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (D_00633C18[i].a == arg1) {
            return i;
        }
    }
    return -1;
}
