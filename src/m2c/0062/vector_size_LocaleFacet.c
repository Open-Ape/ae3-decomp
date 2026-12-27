#include "common.h"
#include "m2c_macros.h"

/* Counts the entries in the list of components of a locale. */
s32 vector_size_LocaleFacet(s32 *arg0) {
    return (s32) (M2C_FIELD(arg0, s32 *, 4) - M2C_FIELD(arg0, s32 *, 0)) >> 2;
}
