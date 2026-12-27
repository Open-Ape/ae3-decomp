#include "common.h"
#include "m2c_macros.h"

M2C_UNK TrapBlut_start();
M2C_UNK TrapBlut_stop();
s8 *operator_new();
void TrapBlutData_construct(s8 *, void *);

typedef struct { s128 a; s128 b; } Blk32;
/* Makes a command list from the named row of trap_blut.exdb; used by breakable objects and their fragments, the
 * fragments start it at once. */
void TrapBlut_construct(s8 **arg0, Blk32 *arg1, s32 arg2) {
    Blk32 sp0;
    u8 flag;
    s8 *temp_v0;

    sp0 = *arg1;
    flag = arg2;
    temp_v0 = (s8 *)operator_new(0x490);
    TrapBlutData_construct(temp_v0, &sp0);
    *arg0 = temp_v0;
    TrapBlut_parseLines(arg0);
    TrapBlut_stop(arg0);
    if (flag != 0) {
        TrapBlut_start(arg0);
    }
}
