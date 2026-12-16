#include "common.h"
#include "m2c_macros.h"

void func_002767F4();
s32 func_00276B68(void *, void *, M2C_UNK, M2C_UNK, f32);
void func_00277118(void *, M2C_UNK, f32);
f32 func_002773D4();
int strcmp(const char *, const char *);

f32 func_0054F6A4(void *arg0, void *arg1, f32 fparg0, f32 fparg1) {
    f32 var_f22;

    var_f22 = 0.0f;
    if (strcmp((const char *)arg0 + 0x1F0, (const char *)arg1) != 0) {
        if (func_00276B68(arg0, arg1, 1, 0, fparg1) != 0) {
            func_002767F4(arg0);
        }
        var_f22 = func_002773D4(arg0, 0, 0);
        if (fparg0 != 1.0f) {
            func_00277118(arg0, 0, fparg0);
            if (fparg0 == 0.0f) {
                var_f22 = 0.0f;
            } else {
                var_f22 /= fparg0;
            }
        }
        M2C_FIELD(arg0, s128 *, 0x1F0) = (s128) M2C_FIELD(arg1, s128 *, 0);
        M2C_FIELD(arg0, s128 *, 0x200) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    }
    return var_f22;
}
