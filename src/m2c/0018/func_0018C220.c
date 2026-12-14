#include "common.h"

s32 func_0037052C(s32);
s32 func_003705AC(void);

s32 func_0018C220(s32 *self) {
    s32 ret;
    if ((u8)func_0037052C(*self) == 0) {
        ret = 0;
    } else {
        *self = func_003705AC();
        ret = 1;
    }
    return ret;
}
