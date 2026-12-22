#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00116568();                         /* extern */
M2C_UNK func_00118674();              /* extern */
extern M2C_UNK (**D_0062E984)();
extern void ****D_006A5AA4;
extern s32 D_006A5AB0;

void func_00130944(void *arg0) {
    s32 var_s1;

    var_s1 = 0;
    do {
        if (M2C_FIELD(((var_s1 * 2) + ((M2C_FIELD(arg0, s32 *, 8) << 8) + M2C_FIELD(arg0, s32 *, 0xC))), s16 *, 0x64) != -1) {
            func_00118674(D_006A5AA4, var_s1);
            func_001179A8(D_006A5AA4, var_s1);
        }
        var_s1 += 1;
    } while (var_s1 < 4);
    func_00116568(D_006A5AB0);
}
