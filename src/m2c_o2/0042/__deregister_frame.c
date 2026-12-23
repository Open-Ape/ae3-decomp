#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001015D0();
s32 *__deregister_frame_info();

void __deregister_frame(s32 **arg0) {
    if (*arg0 != NULL) {
        func_001015D0(__deregister_frame_info(arg0));
    }
}
