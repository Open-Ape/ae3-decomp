#include "common.h"

extern s32 D_006A1794;
void sceSifExitCmd(void);

void sceSifExitRpc(void) {
    sceSifExitCmd();
    D_006A1794 = 0;
}
