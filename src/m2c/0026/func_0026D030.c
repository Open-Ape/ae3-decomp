#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();
M2C_UNK func_00516E04();
void func_00517484(void *, void *);

void func_0026D030(void **arg0) {
    s128 sp;
    void *temp_v0;

    temp_v0 = func_0041B800(0xC);
    func_00517484(temp_v0, &sp);
    func_00516E04(temp_v0, 0x20);
    *arg0 = temp_v0;
}
