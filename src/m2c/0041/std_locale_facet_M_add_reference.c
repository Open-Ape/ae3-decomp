#include "common.h"
#include "m2c_macros.h"

/* Retains a facet when another locale implementation starts sharing it. */
void std_locale_facet_M_add_reference(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 1);
}
