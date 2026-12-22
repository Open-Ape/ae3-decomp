#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
s32 func_003199F8();                     /* extern */
extern M2C_UNK D_0063F1B0;
extern s32 D_0063F1E0;
extern s32 D_0063F1E4;
extern s32 D_0063F1F0[];

void func_0018B740(void) {
    s32 *var_s0;
    s32 temp_t7;

    var_s0 = &D_0063F1E4;
    if (func_003199F8((u8 *)&D_0063F1B0 + (D_0063F1E0 * 0x18), D_0063F1F0[D_0063F1E4]) == 0) {
        goto block_2;
    }
    temp_t7 = D_0063F1E4 + 1;
    D_0063F1E4 = (temp_t7 >= 0xA) ? 0 : temp_t7;
block_2:
    return;
}
