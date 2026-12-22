#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001B092C(void *);                      /* extern */
M2C_UNK func_001B09C8(void *);                      /* extern */
M2C_UNK func_001B0A64(void *);                      /* extern */
M2C_UNK func_001B0AD0(void *);                      /* extern */

void func_001B2260(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_t6;

    temp_t6 = M2C_FIELD(arg2, s32 *, 0x700);
    switch (temp_t6) {                              /* irregular */
    case 0:
        func_001B092C(arg2 + 0x10);
        return;
    case 3:
        func_001B0AD0(arg2 + 0x10);
        return;
    case 2:
        func_001B09C8(arg2 + 0x10);
        return;
    case 1:
        func_001B0A64(arg2 + 0x10);
        return;
    }
}
