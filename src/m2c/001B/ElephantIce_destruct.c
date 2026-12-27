#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_destruct(void *);
M2C_UNK operator_delete(void *);

/* Frees the models of the whole and the broken ice when the elephant is removed. */
void ElephantIce_destruct(void *arg0) {
    void *temp_s0;
    void *temp_s0_2;

    temp_s0 = M2C_FIELD(arg0, void **, 0);
    if (temp_s0 != NULL) {
        Puppet_destruct(temp_s0);
        operator_delete(temp_s0);
        temp_s0_2 = M2C_FIELD(arg0, void **, 4);
        M2C_FIELD(arg0, void **, 0) = NULL;
        if (temp_s0_2 != NULL) {
            Puppet_destruct(temp_s0_2);
            operator_delete(temp_s0_2);
        }
        M2C_FIELD(arg0, void **, 4) = NULL;
    }
}
