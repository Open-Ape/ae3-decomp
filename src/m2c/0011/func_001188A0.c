#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_00497D10(void *);                      /* extern */

void *func_001188A0(void) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x18);
    func_00497D10(temp_v0);
    return temp_v0;
}
