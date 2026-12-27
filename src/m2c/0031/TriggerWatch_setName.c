#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_assign();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

void TriggerWatch_setName(void **arg0, void *arg1) {
    void *temp_t6;

    temp_t6 = *arg0;
    M2C_FIELD(temp_t6, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_t6, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    EntityHandle_assign(temp_t6 + 0x20, 0);
}
