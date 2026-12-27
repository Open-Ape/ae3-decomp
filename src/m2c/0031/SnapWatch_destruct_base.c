#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();

/* Stops following the mark of an object and frees the record; copy for derived classes, not used. */
void SnapWatch_destruct_base(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 == NULL) {
        goto block_3;
    }
    EntityHandle_destruct(temp_s0 + 0x30);
    operator_delete(temp_s0);
    return;
block_3:
    return;
}
