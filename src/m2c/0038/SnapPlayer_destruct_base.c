#include "common.h"
#include "m2c_macros.h"

M2C_UNK snapPlayer_release();
M2C_UNK operator_delete(M2C_UNK *);

/* Copy of the destructor for derived classes, which nothing was found to call. */
void SnapPlayer_destruct_base(M2C_UNK **arg0) {
    M2C_UNK *temp_t7;

    snapPlayer_release();
    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        operator_delete(temp_t7);
    }
}
