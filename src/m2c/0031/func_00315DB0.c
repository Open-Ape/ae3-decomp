#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0032161C())(M2C_UNK);
M2C_UNK func_0041A3B0(void *);

void func_00315DB0(void **arg0) {
    void *temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        M2C_FIELD(M2C_FIELD(temp_t7, void **, 8), s8 *, 0xA1) = 1;
        func_0041A3B0(temp_t7);
    }
    *arg0 = NULL;
}
