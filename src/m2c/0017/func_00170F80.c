#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001874DC();         /* extern */
s32 func_0021D898();                 /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
extern s32 D_00647B84;

void func_00170F80(void *arg0) {
    s128 temp_a1;
    s32 temp_v0;
    void *var_s0;

    var_s0 = arg0;
    temp_a1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s128 *, 0x40);
    temp_v0 = func_0021D898(D_00647B84, temp_a1);
    if (temp_v0 != 0) {
        M2C_FIELD(var_s0, void **, 0x4A0) = (void *) (var_s0 + 0x4B0);
        func_001874DC(var_s0 + 0x440, temp_v0, &temp_a1);
    }
}
