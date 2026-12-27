#include "common.h"
#include "m2c_macros.h"

s32 string_compare();

/* Finds the first entry whose name is not smaller than the given one in the map from names to addresses (rows of exdb
 * files, layouts of the guide). */
void **tree_lowerBound_NamedData(void **out, void **tree, void *key) {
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
