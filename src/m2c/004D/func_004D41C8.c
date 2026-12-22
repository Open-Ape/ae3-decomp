#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004D52B4();                         /* extern */

void func_004D41C8(u8 *arg0) {
    s32 i;
    u8 *p;
    for (i = 0; i < 16; i++) {
        p = (u8 *)(i * 48);
        p += (s32)arg0;
        if (*(s32 *)(p + 484) != 0) {
            func_004D52B4(p + 464);
        }
    }
}
