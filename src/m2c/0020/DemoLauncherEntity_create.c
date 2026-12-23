#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();
void DemoLauncherEntity_construct(void *, void *);

void *DemoLauncherEntity_create(void *arg0) {
    void *p;

    p = func_0041B800(0x8B0);
    DemoLauncherEntity_construct(p, arg0);
    return p;
}
