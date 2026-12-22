#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);     /* extern */
void *func_0054286C();                              /* extern */

void func_005428BC(void *arg0, s32 arg1, s32 arg2) {
    s32 var_s1;
    u16 temp_t7;
    void *temp_v0;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg2;
    temp_v0 = func_0054286C(arg0, arg1);
    if (temp_v0 == NULL) {
        goto block_3;
    }
    temp_t7 = M2C_FIELD(temp_v0, u16 *, 0x72);
    if (!(u8)(temp_t7 & 1)) {
        goto block_3;
    }
    M2C_FIELD(temp_v0, u16 *, 0x72) = (u16) (temp_t7 & 0xFFFE);
    M2C_FIELD(var_s0, s32 *, 0x134) = var_s1;
    M2C_FIELD(var_s0, s32 *, 0x138) = 0;
block_3:
    return;
}
