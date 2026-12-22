#include "common.h"
#include "m2c_macros.h"

#ifdef VERSION_SCPS_15096
extern u16 D_0063F9C0[];

/* One table for all codes; 0xFFFF is not in it. */
s32 func_001F1258(u16 arg0) {
    if (arg0 < 0xFFFF)
        return D_0063F9C0[arg0];
    return 0;
}
#else
u16 func_001F13AC(s32);

s32 func_001F1258(u16 arg0) {
    return func_001F13AC(arg0 & 0xFFFF);
}
#endif
