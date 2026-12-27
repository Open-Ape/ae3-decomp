#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(s32);

/* Second copy of the destructor: frees the data of a stored hit. */
void DamageRecord_destruct_base(s32 *arg0) {
    operator_delete(*arg0);
}
