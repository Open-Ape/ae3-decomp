#include "common.h"

void *func_00208B74(void);                            /* extern */
void *func_00208C38(void);                            /* extern */
void *func_0029BFF0(void);                            /* extern */
extern u8 D_00635260;
extern u8 D_006354D0;

void *func_0015958C(void) {
#ifndef VERSION_SCPS_15096
    if (D_00635260 != 0) {
        D_00635260 = 0;
        if (D_006354D0 != 0) {
            return func_00208B74();
        }
        return func_00208C38();
    }
#endif
    return func_0029BFF0();
}
