#include "common.h"
#include "m2c_macros.h"

s32 string_compare();

/* First entry whose file name is not smaller than the given one; used before a font is added or read. */
void **FontMap_lowerBound(void **out, void **tree, void *key) {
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
