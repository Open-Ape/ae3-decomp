#include "common.h"
void _sceFsSemInit(void);
s32 WaitSema(s32);
extern s32 D_006A1824;
s32 _sceFsWaitS(s32 a) {
    _sceFsSemInit();
    WaitSema(D_006A1824);
    return 0;
}
