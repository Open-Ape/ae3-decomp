#include "common.h"

s32 func_00251040(void *table, const char *file);

/* matching device: folder disables sibling calls to retain the wrapper return. */
s32 func_00252B8C(void **arg0, const char *file) {
    return func_00251040(arg0[0], file);
}
