#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026EAE8();                            /* extern */
M2C_UNK func_003626D8();                            /* extern */
M2C_UNK func_003631CC();                            /* extern */
M2C_UNK func_003647B8();                            /* extern */
M2C_UNK sceGsSyncV(M2C_UNK);                     /* extern */
M2C_UNK func_00438BC0();                            /* extern */

/* Not a function of its own in the Japanese version: func_0020897C has these calls in place there. */
void func_00208734(void) {
    func_003647B8();
    func_003626D8();
    func_003631CC();
    sceGsSyncV(0);
    sceGsSyncV(0);
    func_0026EAE8();
    func_00438BC0();
}
