#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_assign();
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
void *func_0041B800();

void func_003149B0(void **arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x30);
    *arg0 = temp_v0;
    M2C_FIELD(temp_v0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, s32 *, 0x20) = 0;
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    EntityHandle_assign(temp_v0 + 0x20, 0);
}
