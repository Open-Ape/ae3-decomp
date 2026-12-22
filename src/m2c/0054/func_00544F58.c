#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);     /* extern */
extern void *D_006939CC;
extern s32 D_006939D0;

void func_00544F58(void *arg0) {
    void *temp_t7;
    void *var_t6;

    D_006939D0 -= 1;
    if (D_006939CC != arg0) {
        goto block_2;
    }
    D_006939CC = M2C_FIELD(arg0, void **, 0x8C);
    return;
block_2:
    var_t6 = D_006939CC;
loop_3:
    temp_t7 = M2C_FIELD(var_t6, void **, 0x8C);
    if (temp_t7 == NULL) {
        goto block_9;
    }
    if (temp_t7 != arg0) {
        goto block_6;
    }
    goto block_8;
block_6:
    var_t6 = temp_t7;
    goto loop_3;
block_8:
    M2C_FIELD(var_t6, void **, 0x8C) = (void *) M2C_FIELD(temp_t7, void **, 0x8C);
block_9:
    return;
}
