#include "common.h"
#include "m2c_macros.h"

M2C_UNK AreaPath_destruct(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);

void routeSlot_set(M2C_UNK ***arg0, M2C_UNK **arg1) {
    M2C_UNK **temp_s0;

    temp_s0 = *arg0;
    if (arg1 != temp_s0) {
        if (temp_s0 != NULL) {
            AreaPath_destruct(temp_s0);
            operator_delete(temp_s0);
        }
        *arg0 = arg1;
    }
}
