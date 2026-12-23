#include "common.h"

void *func_0041B800();
void func_00598CDC(void *, s32);

void *func_003345B4(s32 arg0) {
    void *p;

    p = func_0041B800(0xD0);
    func_00598CDC(p, arg0);
    return p;
}
