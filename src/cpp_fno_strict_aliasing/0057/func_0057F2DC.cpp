/* matching device: -fno-strict-aliasing orders the guard and member stores */
#include "common.h"

struct B_0024BA80 {
    B_0024BA80() throw();
#ifdef VERSION_SCPS_15096
    u8 pad[0x78];
#else
    u8 pad[0x188];
#endif
    s32 a;
    u8 pad18C[0x70];
    s32 b;
};
extern "C" void func_0031A240(void *, s32);
extern "C" s32 func_0031A3C8();
extern "C" int atexit(void (*)());
extern "C" s8 D_0072D390;
extern "C" B_0024BA80 D_00772180;
inline void *operator new(unsigned int, void *p) { return p; }

extern "C" void func_0057F2DC(s32 unused, s32 arg)
{
    if (!D_0072D390) {
        B_0024BA80 *p = new (&D_00772180) B_0024BA80;
        p->a = 0;
        p->b = 0;
        D_0072D390 = 1;
        atexit((void (*)())func_0031A3C8);
    }
    func_0031A240(&D_00772180, arg);
}
