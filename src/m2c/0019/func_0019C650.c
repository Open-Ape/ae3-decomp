#include "common.h"
#include "m2c_macros.h"

s32 func_0017C88C();                 /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
extern f32 D_00635488;

s32 func_0019C650(void *arg0, void *arg1) {
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x7DC) - D_00635488;
    M2C_FIELD(arg0, f32 *, 0x7DC) = temp_f1;
    if (temp_f1 < 0.0f) {
        func_0017C88C(arg1, 4);
    }
    return 0;
}
