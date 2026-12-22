#include "common.h"
#include "m2c_macros.h"

M2C_UNK InitThread();                            /* extern */
M2C_UNK InitTLBFunctions();                            /* extern */
M2C_UNK InitSystemCallTableAddress();                            /* extern */
M2C_UNK InitExecPS2();                            /* extern */
M2C_UNK InitAlarm();                            /* extern */
M2C_UNK InitTimer(M2C_UNK);                     /* extern */
M2C_UNK StartTimerSystemTime();                            /* extern */
void func_00441B70();                               /* static */

void _InitSys(void) {
    supplement_crt0();
    InitSystemCallTableAddress();
    InitAlarm();
    InitTimer(2);
    StartTimerSystemTime();
    InitThread();
    InitExecPS2();
    InitTLBFunctions();
    func_00441B70();
}
