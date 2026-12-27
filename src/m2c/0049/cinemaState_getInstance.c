#include "common.h"
#include "m2c_macros.h"

M2C_UNK CinemaState_construct();
s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK **operator_new();
extern M2C_UNK **D_006A5A98 __attribute__((weak));

/* The object that knows the current and the next step of the film mode; it is made at the first call and never deleted. */
M2C_UNK **cinemaState_getInstance(void) {
    if (D_006A5A98 == NULL) {
        M2C_UNK **p = operator_new(0x14);
        CinemaState_construct(p);
        D_006A5A98 = p;
    }
    return D_006A5A98;
}
