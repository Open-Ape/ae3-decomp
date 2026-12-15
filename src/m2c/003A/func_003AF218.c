#include "common.h"

s32 func_003A9670(void *);
void *func_003A9660(void *);
s32 func_003A9458(void *);
s32 *func_003A9448(void *);

s32 func_003AF218(void *p) {
    void *x;
    if (!func_003A9670(p)) {
        return 0;
    }
    x = func_003A9660(p);
    if (!func_003A9458(x)) {
        return 0;
    }
    return *func_003A9448(x);
}
