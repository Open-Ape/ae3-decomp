#include "common.h"

s32 func_0023D928();                              /* extern */

s32 func_0023D940(s8 *arg0, s8 *arg1) {
    while (func_0023D928(*arg0) != 0) {
        s32 a = func_0023D928(*arg0++);
        if (a != func_0023D928(*arg1++)) {
            return 0;
        }
    }
    return func_0023D928(*arg0) == func_0023D928(*arg1);
}
