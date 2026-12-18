#include "common.h"
#include "m2c_macros.h"

unsigned char func_003168AC(char *);
s32 func_00316FD0(void);

s32 func_003102F0(void *arg0)
{
    s32 flag = M2C_FIELD(arg0, s32 *, 0xC) & 1;
    /* matching device: preserve the byte conversion after the bit test. */
    asm("" : "+r"(flag));
    if ((flag & 0xFF) && !M2C_FIELD(arg0, s32 *, 0x40)) {
        s32 result = 0;

        if (!M2C_FIELD(arg0, s32 *, 0x34)) {
            if (func_003168AC(M2C_FIELD(arg0, char **, 0x20)))
                result = func_00316FD0() != 0;
        }

        return result;
    }
    return 0;
}
