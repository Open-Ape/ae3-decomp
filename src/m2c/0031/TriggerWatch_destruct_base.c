#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();

/* Ends the observation of a trigger and frees its record; copy for derived classes, not used. */
void TriggerWatch_destruct_base(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 == NULL) {
        goto block_3;
    }
    EntityHandle_destruct(temp_s0 + 0x20);
    operator_delete(temp_s0);
    return;
block_3:
    return;
}
