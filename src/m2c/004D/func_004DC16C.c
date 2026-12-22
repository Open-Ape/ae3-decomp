#include "common.h"

void func_004DB5F0();                     /* static */
extern void *D_006A32A8;
extern void *D_006ADC78;

void func_004DC16C(void ***arg0) {
    void ***var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006ADC78;
    func_004DB5F0((u8 *)arg0 + 0x340);
    *var_s0 = &D_006A32A8;
    return;
}
