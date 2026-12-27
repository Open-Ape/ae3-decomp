#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK *);
M2C_UNK vector_destruct_Entity(M2C_UNK *);

/* Frees the list of touched range switches when a car is removed. */
void CarInterface_destruct(M2C_UNK **arg0) {
    M2C_UNK *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        vector_destruct_Entity(temp_s0);
        operator_delete(temp_s0);
    }
}
