#include "common.h"
#include "m2c_macros.h"

void func_0024BFF8(void);
void func_00319DB8(s32, s32);
void func_00408D28(void *);
void func_0036EDE8(s32);
void *func_0031A334(void);
extern s32 D_00696D60;

void func_0031A1B4(u8 *arg0) {
    s32 *p;
    s32 i;

    p = (s32 *)arg0;
    func_0024BFF8();
    for (i = 2; i >= 0; i--) {
#ifdef VERSION_SCPS_15096
        func_00319DB8(p[0xD4 / 4], p[0xC8 / 4]);
#else
        func_00319DB8(p[0x1E4 / 4], p[0x1D8 / 4]);
#endif
        p++;
    }
#ifdef VERSION_SCPS_15096
    func_00408D28(arg0 + 0x80);
    func_0036EDE8(*(s32 *)(arg0 + 0x78));
#else
    func_00408D28(arg0 + 0x190);
    func_0036EDE8(*(s32 *)(arg0 + 0x188));
#endif
    if (D_00696D60 != 0) {
        func_0036EDE8(D_00696D60);
    }
    *((u8 *)func_0031A334() + 0xC) = 0;
}
