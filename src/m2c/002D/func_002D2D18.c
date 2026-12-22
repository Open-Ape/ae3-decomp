#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00254FF0(void **);                     /* extern */
M2C_UNK func_002D27E8(void *);                      /* extern */
M2C_UNK func_0041A3B0(void **);                     /* extern */
extern void *D_00693CCC;

void func_002D2D18(void) {
    void **temp_s0;
    void *temp_s1;

    temp_s1 = D_00693CCC;
    M2C_FIELD(temp_s1, s16 *, 0x564) = -1;
    func_002D27E8(temp_s1);
    temp_s0 = M2C_FIELD(temp_s1, void ***, 0x540);
    if (temp_s0 != NULL) {
        func_00254FF0(temp_s0);
        func_0041A3B0(temp_s0);
        M2C_FIELD(temp_s1, void ***, 0x540) = NULL;
    }
}
