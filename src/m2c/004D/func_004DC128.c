#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                    /* extern */
void func_004DB5F0();                     /* static */
extern void *D_006A32A8;
extern void *D_006ADC78;

void func_004DC128(void ***arg0) {
    void ***var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006ADC78;
    func_004DB5F0((u8 *)arg0 + 0x340);
    *var_s0 = &D_006A32A8;
    func_0041A3B0(var_s0);
    return;
}
