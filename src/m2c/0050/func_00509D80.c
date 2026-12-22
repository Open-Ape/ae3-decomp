#include "common.h"
#include "m2c_macros.h"

s32 func_00627E60(); /* extern */

void **func_00509D80(void **out, void **tree, void *key) {
    void *candidate = *tree;
    void *node = M2C_FIELD(candidate, void **, 4);
    while (node != NULL) {
        if (func_00627E60((u8 *)node + 16, key) >= 0) {
            candidate = node;
            node = M2C_FIELD(node, void **, 8);
        } else {
            node = M2C_FIELD(node, void **, 12);
        }
    }
    *out = candidate;
    return out;
}
