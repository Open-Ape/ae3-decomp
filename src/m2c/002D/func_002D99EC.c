#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EA018(); /* extern */
M2C_UNK func_0035AB88();        /* extern */
void *func_0041B800();                       /* extern */
M2C_UNK func_0054F438();                      /* extern */
extern void *D_00693D24;
extern M2C_UNK D_006FD850;

void func_002D99EC(void) {
    u8 sp[0x20];
    void *temp_v0;

    temp_v0 = func_0041B800(0x20);
    func_0054F438(temp_v0);
    D_00693D24 = temp_v0;
    func_0035AB88(sp, &D_006FD850);
    func_001EA018(sp, 0, 0);
}
