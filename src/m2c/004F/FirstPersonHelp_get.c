#include "common.h"
#include "m2c_macros.h"

s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK operator_delete();
M2C_UNK **operator_new();
extern M2C_UNK **buttonHelp_instance __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));
extern M2C_UNK **D_006AE668 __attribute__((weak));

/* The only object with the help for looking around; the argument 1 deletes it instead, when the stage displays are
 * deleted. */
M2C_UNK **FirstPersonHelp_get(s32 arg0) {
    void *p = D_006AE668;
    if (p != NULL && (arg0 & 0xFF)) {
        FirstPersonHelp_destruct(p);
        operator_delete(p);
        D_006AE668 = NULL;
    } else if (D_006AE668 == NULL) {
        p = (void *)operator_new(0x20);
        FirstPersonHelp_construct(p);
        D_006AE668 = p;
    }
    return D_006AE668;
}
