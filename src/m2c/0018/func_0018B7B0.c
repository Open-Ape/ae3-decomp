#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
M2C_UNK func_00319968();                      /* extern */
extern M2C_UNK D_0063F1B0;

void func_0018B7B0(void) {
    s32 var_s0;
    void *temp_a0;

    var_s0 = 0;
loop_1:
    temp_a0 = (u8 *)&D_0063F1B0 + (var_s0 * 0x18);
    var_s0 += 1;
    func_00319968(temp_a0);
    if (var_s0 < 2) {
        goto loop_1;
    }
    return;
}
