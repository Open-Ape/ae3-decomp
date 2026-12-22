#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038A7C4(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */

void func_0038A900(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0xE4);
    if (temp_t7 != NULL) {
        func_0041A3B0(temp_t7);
        M2C_FIELD(arg0, void **, 0xE4) = NULL;
    }
    func_0038A7C4(arg0);
}
