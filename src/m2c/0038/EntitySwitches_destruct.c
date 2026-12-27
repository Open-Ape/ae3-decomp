#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK *);

/* Frees the switches for touch, display and collision; called when the object is deleted. */
void EntitySwitches_destruct(M2C_UNK **arg0) {
    operator_delete(*arg0);
}
