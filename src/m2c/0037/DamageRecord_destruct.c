#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(void *);

/* Frees the data of a stored hit; called when its damage has been counted or the struck object disappears. */
void DamageRecord_destruct(void **arg0) {
    operator_delete(*arg0);
}
