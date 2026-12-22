#include "common.h"
#include "m2c_macros.h"

M2C_UNK scePad2Init(M2C_UNK);                     /* extern */
s32 sceDbcInit();                                /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_00517C1C(void *);                      /* extern */
extern void *D_00649728;

void func_0026EA94(void) {
    void *temp_v0;

    if (sceDbcInit() == 1) {
        scePad2Init(0);
    }
    temp_v0 = func_0041B800(0x50);
    func_00517C1C(temp_v0);
    D_00649728 = temp_v0;
}
