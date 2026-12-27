#include "common.h"

/* Gives the address of one entry in the list of components of a locale, without checking the index. */
s32 *vector_index_LocaleFacet(s32 *arg0, u32 arg1) {
    return *arg0 + (arg1 * 4);
}
