#include "common.h"
#include "m2c_macros.h"

s32 func_0020BA94(void);
s32 func_002A1988(void);

/* matching device: keep both shared exits. */
u8 func_0057FA3C(void *self)
{
    s32 state;

    if (func_002A1988())
        goto yes;
    state = M2C_FIELD(self, s32 *, 0x428);
    if (state == 2)
        goto yes;
    if (state != 1)
        goto no;
    if (func_0020BA94() == (s32)self)
        goto no;
yes:
    return 1;
no:
    return 0;
}
