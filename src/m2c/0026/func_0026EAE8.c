#include "common.h"
#include "m2c_macros.h"

M2C_UNK scePad2End();                            /* extern */
M2C_UNK sceDbcEnd();                            /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_00517D38(void *);                      /* extern */
extern void *D_00649728;

void func_0026EAE8(void) {
    void *temp_s0;

    temp_s0 = D_00649728;
    if (temp_s0 != NULL) {
        func_00517D38(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00649728 = NULL;
    scePad2End();
    sceDbcEnd();
}
