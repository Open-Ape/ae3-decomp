#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00240280(void);                            /* extern */
extern void *D_006490CC;

void func_002405F8(s128 arg0, s128 arg1) {
    func_00240280();
    M2C_FIELD(D_006490CC, s128 *, 0x50) = arg1;
    M2C_FIELD(D_006490CC, s128 *, 0x40) = arg0;
    M2C_FIELD(D_006490CC, s8 *, 0x30) = 1;
}
