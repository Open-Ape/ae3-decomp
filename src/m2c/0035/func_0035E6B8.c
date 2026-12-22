#include "common.h"

void *func_0035E744(u32);                              /* extern */

f32 func_0035E21C(void *);
f32 func_0035E6B8(u32 arg0) {
    if (arg0 < 2U) {
        return func_0035E21C(func_0035E744(arg0));
    }
    return 0.0f;
}
