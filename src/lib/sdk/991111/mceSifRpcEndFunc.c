#include "common.h"

extern s32 D_006A1824;
s32 SignalSema(s32);
extern s32 D_0069E610;
s32 iSignalSema(s32);



void mceSifRpcEndFunc(void) {
    iSignalSema(D_0069E610);
}
