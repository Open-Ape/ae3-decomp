#include "common.h"

s32 func_003A9670(void *);
void *func_003A9660(void *);
s32 func_003A9438(void *);
s32 *func_003A9430(void *);

s32 func_003AF1B8(void *p) {
    void *x;
    if (!func_003A9670(p)) {
        return 0;
    }
    x = func_003A9660(p);
    if (!func_003A9438(x)) {
        return 0;
    }
    return *func_003A9430(x);
}
