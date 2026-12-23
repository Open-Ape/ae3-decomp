#include "common.h"

extern void *D_006AF340 __attribute__((weak));
extern void *func_0041B800(u32 n);
extern s32 func_00508DE4(void *p);
extern void func_00508E50(void *p);

void func_0024CF38(void)
{
    if (D_006AF340 == 0) {
        void *p = func_0041B800(0x464);
        func_00508DE4(p);
        D_006AF340 = p;
    }
    func_00508E50(D_006AF340);
}
