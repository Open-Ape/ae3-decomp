#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001DF398(s32);                         /* extern */
s32 func_001E96DC();                                /* extern */
M2C_UNK func_001F1930();                            /* extern */
M2C_UNK func_001F1E88();                            /* extern */
extern s32 D_006496FC;

void func_001F1E90(void *arg0) {
    func_001F1E88();
    func_001F1930();
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 1);
    if (D_006496FC & 0x200) {
        func_001DF398(func_001E96DC());
    }
}
