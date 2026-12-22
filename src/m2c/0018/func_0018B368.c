#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
extern M2C_UNK D_0063DD10;

s32 func_0018B368(s32 arg0) {
    s32 var_t4;
    void *temp_v0;

    var_t4 = 0;
loop_1:
    temp_v0 = (u8 *)&D_0063DD10 + (var_t4 * 0xC);
    var_t4 += 1;
    if (M2C_FIELD(temp_v0, s32 *, 0x1024) != arg0) {
        goto block_3;
    }
    return M2C_FIELD(temp_v0, s32 *, 0x102C);
block_3:
    if (var_t4 < 0x40) {
        goto loop_1;
    }
    return 0;
}
