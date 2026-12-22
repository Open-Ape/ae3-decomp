#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00283D90();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_00649DC0;

void func_00283E30(void) {
    func_0041A3B0(D_00649DC0);
    D_00649DC0 = NULL;
    func_00283D90();
}
