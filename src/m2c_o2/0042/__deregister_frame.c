#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();
s32 *__deregister_frame_info();

void __deregister_frame(s32 **arg0) {
    if (*arg0 != NULL) {
        free(__deregister_frame_info(arg0));
    }
}
