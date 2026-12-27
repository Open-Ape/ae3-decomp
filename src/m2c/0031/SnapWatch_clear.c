#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();

/* Forgets the object whose mark is followed, so that later updates change nothing; nobody is known to call it. */
void SnapWatch_clear(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 == NULL) {
        goto block_2;
    }
    EntityHandle_destruct(temp_s0 + 0x30);
    operator_delete(temp_s0);
    *arg0 = NULL;
block_2:
    return;
}
