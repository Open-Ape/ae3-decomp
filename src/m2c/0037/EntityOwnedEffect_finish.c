#include "common.h"
#include "m2c_macros.h"

/* Marks a small effect of a stage object as finished; its list deletes it at the next drawing. */
void EntityOwnedEffect_finish(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4) = 1;
}
