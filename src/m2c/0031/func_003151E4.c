#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
M2C_UNK func_0041A3B0();

void func_003151E4(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 == NULL) {
        goto block_2;
    }
    EntityHandle_destruct(temp_s0 + 0x30);
    func_0041A3B0(temp_s0);
    *arg0 = NULL;
block_2:
    return;
}
