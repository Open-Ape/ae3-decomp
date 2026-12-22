#include "common.h"

void func_00159C04(s32 arg0);                       /* static */
extern s32 D_006354CC;

void func_00159BEC(void) {
#if defined(VERSION_SCES_53642)
    func_00159C04(4);
#elif defined(VERSION_SCPS_15096)
    D_006354CC = 0;
#else
    func_00159C04(2);
#endif
}
