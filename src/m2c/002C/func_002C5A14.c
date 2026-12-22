#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);                         /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_0038D4FC(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */

void func_002C5A14(void *arg0) {
    void *temp_s0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x80);
    if (temp_t7 != NULL) {
        func_0038D4FC(temp_t7);
        temp_s0 = M2C_FIELD(arg0, void **, 0x80);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
    }
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0xB8)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0xB8)));
    }
    func_0041A3B0(arg0);
}
