#include "common.h"
#include "m2c_macros.h"

s32 string_compare();

/* First entry of the map of named values whose name does not come before the given one. */
void **tree_lowerBound_ValueInterface(void **out, void **tree, void *key) {
    void *candidate = *tree;
    void *node = M2C_FIELD(candidate, void **, 4);
    while (node != NULL) {
        if (string_compare((u8 *)node + 16, key) >= 0) {
            candidate = node;
            node = M2C_FIELD(node, void **, 8);
        } else {
            node = M2C_FIELD(node, void **, 12);
        }
    }
    *out = candidate;
    return out;
}
