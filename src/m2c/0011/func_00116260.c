#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00428C70();                    /* extern */
void (**func_00498AB8(M2C_UNK))();                  /* extern */

typedef struct { s16 a; s16 b; s8 c; u8 pad[0x3F]; } S116260;
void func_00116260(s32 *arg0) {
    s32 *var_s0;
    s32 var_t4;
    void *temp_t7;

    var_s0 = arg0;
    func_00428C70(*arg0, 0x3FC);
    for (var_t4 = 0; var_t4 < 0xF; var_t4++) {
        S116260 *p = (S116260 *)((var_t4 * 0x44) + *var_s0);
        p->a = -1;
        p->b = -1;
        p->c = 0;
    }
}
