#include "common.h"
#include "m2c_macros.h"

M2C_UNK InitThread();
M2C_UNK InitTLBFunctions();
M2C_UNK InitSystemCallTableAddress();
M2C_UNK InitExecPS2();
M2C_UNK InitAlarm();
M2C_UNK InitTimer(M2C_UNK);
M2C_UNK StartTimerSystemTime();
void sceSifInitRebootNotify();

void _InitSys(void) {
    supplement_crt0();
    InitSystemCallTableAddress();
    InitAlarm();
    InitTimer(2);
    StartTimerSystemTime();
    InitThread();
    InitExecPS2();
    InitTLBFunctions();
    sceSifInitRebootNotify();
}
