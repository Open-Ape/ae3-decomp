#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(void *, s32))(M2C_UNK);       /* extern */
M2C_UNK func_001D9AA0(M2C_UNK);                     /* extern */
M2C_UNK func_001E93E4();                            /* extern */
M2C_UNK func_0024788C();                            /* extern */
M2C_UNK func_002537F0();                            /* extern */
M2C_UNK func_00253F20(void *);                      /* extern */
M2C_UNK func_00256C94();                            /* extern */
M2C_UNK func_0031A474();                            /* extern */
M2C_UNK func_003577FC();                            /* extern */
M2C_UNK func_00359180();                            /* extern */
M2C_UNK func_0037041C();                            /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
extern void *D_0064943C;

void func_0015B480(void) {
    void *temp_s0;

#ifndef VERSION_SCPS_15096
    func_001E93E4();
#endif
    func_0031A474();
    func_0024788C();
    temp_s0 = D_0064943C;
    if (temp_s0 != NULL) {
        func_00253F20(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_002537F0();
    func_00359180();
    func_00256C94();
    func_003577FC();
    func_0037041C();
    func_001D9AA0(0);
}
