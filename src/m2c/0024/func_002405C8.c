#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00240280(void);                            /* extern */
extern void *D_006490CC;

void func_002405C8(s128 arg0) {
    func_00240280();
    M2C_FIELD(D_006490CC, s128 *, 0x20) = arg0;
}
