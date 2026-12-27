#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_clear(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);

/* Frees the layout of the help for time attack and free play when the travel station closes. */
void StageModeHelp_destruct(M2C_UNK ***arg0) {
    M2C_UNK **temp_s0;

    Layout_clear(*arg0);
    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        Layout_clear(temp_s0);
        operator_delete(temp_s0);
    }
}
